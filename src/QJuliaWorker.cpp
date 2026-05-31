// C++ Libraries
#include <cmath>

// Linux Libraries
#include <pthread.h>
#include <sched.h>

// Custom Libraries
#include "inc/HexFrameData.hpp"
#include "inc/QJuliaWorker.hpp"

QJuliaWorker::QJuliaWorker(quint32 c, quint32 r, quint32 id) :
	QObject(),
	escapeResults((2u*c + 1u)*(2u*r + 1u), 0u),
	biggerImage(2u*c + 1u, 2u*r + 1u, QImage::Format_RGB32),
	finalImage(c, r, QImage::Format_RGB32),
	numberOfColumns(c),
	numberOfRows(r),
	biggerNumberOfColumns(2u*c + 1u),
	biggerNumberOfRows(2u*r + 1u),
	coreId(id)
{
}

QRgb QJuliaWorker::ComputeColor(QRgb tl, QRgb tc, QRgb tr, QRgb ml, QRgb mc, QRgb mr, QRgb bl, QRgb bc, QRgb br)
{
	constexpr auto TL_LOAD = 625;
	constexpr auto TC_LOAD = 1250;
	constexpr auto TR_LOAD = 625;
	
	constexpr auto ML_LOAD = 1250;
	constexpr auto MC_LOAD = 2500;
	constexpr auto MR_LOAD = 1250;
	
	constexpr auto BL_LOAD = 625;
	constexpr auto BC_LOAD = 1250;
	constexpr auto BR_LOAD = 625;
	
	constexpr auto FULL_LOAD = TL_LOAD + TC_LOAD + TR_LOAD + ML_LOAD + MC_LOAD + MR_LOAD + BL_LOAD + BC_LOAD + BR_LOAD;
	constexpr auto ROUND = FULL_LOAD/2;
	
	const auto r =	qRed(tl)*TL_LOAD + qRed(tc)*TC_LOAD + qRed(tr)*TR_LOAD		+ qRed(ml)*ML_LOAD + qRed(mc)*MC_LOAD + qRed(mr)*MR_LOAD	+ qRed(bl)*BL_LOAD + qRed(bc)*BC_LOAD + qRed(br)*BR_LOAD	+ ROUND;
	const auto g =	qGreen(tl)*TL_LOAD + qGreen(tc)*TC_LOAD + qGreen(tr)*TR_LOAD	+ qGreen(ml)*ML_LOAD + qGreen(mc)*MC_LOAD + qGreen(mr)*MR_LOAD	+ qGreen(bl)*BL_LOAD + qGreen(bc)*BC_LOAD + qGreen(br)*BR_LOAD	+ ROUND;
	const auto b =	qBlue(tl)*TL_LOAD + qBlue(tc)*TC_LOAD + qBlue(tr)*TR_LOAD	+ qBlue(ml)*ML_LOAD + qBlue(mc)*MC_LOAD + qBlue(mr)*MR_LOAD	+ qBlue(bl)*BL_LOAD + qBlue(bc)*BC_LOAD + qBlue(br)*BR_LOAD	+ ROUND;
	
	return qRgb( r/FULL_LOAD, g/FULL_LOAD, b/FULL_LOAD );
}

void QJuliaWorker::computeFrame(const utl::HexFrameData& newFrameData)
{
	QJuliaWorker::setUpLoop(newFrameData);
	QJuliaWorker::runLoop();
	QJuliaWorker::saveImage();
	
	emit QJuliaWorker::doneWorking();
}

QRgb QJuliaWorker::DetermineColor(quint16 value)
{
	if (value >= QJuliaWorker::ITERATION_MAX)
		return qRgb(0, 0, 0);
	
	static constexpr auto THRESHOLD_1 = 50u;
	static constexpr auto THRESHOLD_2 = 100u;
	static constexpr auto COLORS = std::array{	qRgb(153, 153, 153),	// GREY
							qRgb(255, 102, 102),	// RED
							qRgb(255, 178, 102),	// ORANGE
							qRgb(255, 255, 102),	// YELLOW
							qRgb(102, 255, 102),	// GREEN
							qRgb(102, 255, 255),	// BLUE
							qRgb(102, 178, 255),	// INDIGO
							qRgb(102, 102, 255),	// VIOLET
							qRgb(178, 102, 255)	// PURPLE
						};
	
	if (value < THRESHOLD_1)
		return QJuliaWorker::GetColor(COLORS[0u], COLORS[1u], static_cast<utl::FloatingType>(value)/static_cast<utl::FloatingType>(THRESHOLD_1));
	
	const auto rmd = (value - THRESHOLD_1) % THRESHOLD_2;
	const auto quo = (value - THRESHOLD_1) / THRESHOLD_2;
	
	const auto index1 = quo % (COLORS.size() - 1u);
	const auto index2 = (quo + 1u) % (COLORS.size() - 1u);
	const auto ratio = static_cast<utl::FloatingType>(rmd)/static_cast<utl::FloatingType>(THRESHOLD_2);
	
	return QJuliaWorker::GetColor(COLORS[index1 + 1u], COLORS[index2 + 1u], ratio);
}

quint16 QJuliaWorker::evaluatePoint(const utl::ComplexType& startingPoint) const
{
	auto point = startingPoint;
	auto count = 0u;
	
	while (count < QJuliaWorker::ITERATION_MAX and std::norm(point) < QJuliaWorker::escapeRadius)
	{
		point = QJuliaWorker::juliaFunction(point);
		++count;
	}
	
	return count;
}

QRgb QJuliaWorker::GetColor(QRgb c1, QRgb c2, utl::FloatingType ratio)
{
	const auto r = static_cast<utl::FloatingType>(qRed(c1))*(1_f - ratio)	+ static_cast<utl::FloatingType>(qRed(c2))*ratio	+ 0.5_f;
	const auto g = static_cast<utl::FloatingType>(qGreen(c1))*(1_f - ratio)	+ static_cast<utl::FloatingType>(qGreen(c2))*ratio	+ 0.5_f;
	const auto b = static_cast<utl::FloatingType>(qBlue(c1))*(1_f - ratio)	+ static_cast<utl::FloatingType>(qBlue(c2))*ratio	+ 0.5_f;
	
	return qRgb( static_cast<qint32>(r), static_cast<qint32>(g), static_cast<qint32>(b) );
}

void QJuliaWorker::pinThreadToCore(void)
{
	if (QJuliaWorker::coreId != compl(0u))
	{
		cpu_set_t cpuset;
		
		CPU_ZERO(&cpuset);
		CPU_SET(QJuliaWorker::coreId, &cpuset);
		
		const auto someThread = pthread_self();
		const auto error = pthread_setaffinity_np(someThread, sizeof(cpu_set_t), &cpuset);

		if (error != 0)
		{
			emit QJuliaWorker::failedToUseCore(QJuliaWorker::coreId);
			return;
		}
		
		QJuliaWorker::coreId = compl(0u);
	}
	
	emit QJuliaWorker::readyToWork();
}

bool QJuliaWorker::saveImage(void)
{
	const auto columnSkip = QJuliaWorker::biggerNumberOfColumns + 1u;
	auto it = reinterpret_cast<QRgb*>( QJuliaWorker::biggerImage.bits() );
	
	for (const auto& value : QJuliaWorker::escapeResults)
	{
		*it = QJuliaWorker::DetermineColor(value);
		++it;
	}
	
	auto tlit = reinterpret_cast<const QRgb*>( QJuliaWorker::biggerImage.bits() );
	auto tcit = tlit + 1u;
	auto trit = tcit + 1u;
	
	auto mlit = tlit + QJuliaWorker::biggerNumberOfColumns;
	auto mcit = mlit + 1u;
	auto mrit = mcit + 1u;
	
	auto blit = mlit + QJuliaWorker::biggerNumberOfColumns;
	auto bcit = blit + 1u;
	auto brit = bcit + 1u;
	
	auto itt = reinterpret_cast<QRgb*>( QJuliaWorker::finalImage.bits() );
	
	for (auto r = 0u; r < QJuliaWorker::numberOfRows; ++r)
	{
		for (auto c = 0u; c < QJuliaWorker::numberOfColumns; ++c)
		{
			*itt = QJuliaWorker::ComputeColor(*tlit, *tcit, *trit, *mlit, *mcit, *mrit, *blit, *bcit, *brit);
			++itt;
			
			tlit += 2u;
			tcit += 2u;
			trit += 2u;
			
			mlit += 2u;
			mcit += 2u;
			mrit += 2u;
			
			blit += 2u;
			bcit += 2u;
			brit += 2u;
		}
		
		tlit += columnSkip;
		tcit += columnSkip;
		trit += columnSkip;
		
		mlit += columnSkip;
		mcit += columnSkip;
		mrit += columnSkip;
		
		blit += columnSkip;
		bcit += columnSkip;
		brit += columnSkip;
	}
	
	const auto fileName = "output/" + QString::number(QJuliaWorker::frameId) + ".png";
	const auto success = QJuliaWorker::finalImage.save(fileName, "PNG", 100);
	
	return success;
}

void QJuliaWorker::setUpLoop(const utl::HexFrameData& newFrameData)
{
	QJuliaWorker::coeffA = newFrameData.coeffA;
	QJuliaWorker::coeffB = newFrameData.coeffB;
	QJuliaWorker::coeffC = newFrameData.coeffC;
		
	QJuliaWorker::heightStep = newFrameData.height/static_cast<utl::FloatingType>(QJuliaWorker::numberOfRows*2u - 2u);
	QJuliaWorker::widthStep = newFrameData.width/static_cast<utl::FloatingType>(QJuliaWorker::numberOfColumns*2u - 2u);
	QJuliaWorker::topLeftPoint = newFrameData.topLeftCorner - utl::ComplexType(QJuliaWorker::widthStep, QJuliaWorker::heightStep);
	
	const auto newA = std::norm(QJuliaWorker::coeffA);
	const auto newB = std::norm(QJuliaWorker::coeffB) + 1.001_f;
	const auto newDelta = newB*newB + 4_f*newA*std::norm(QJuliaWorker::coeffC);
	
	QJuliaWorker::escapeRadius = 2_f*(std::sqrt(newDelta) + newB)/(2_f*newA);
	QJuliaWorker::frameId = newFrameData.frameId;
}
