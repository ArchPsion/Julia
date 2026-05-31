#ifndef __Q_JULIA_WORKER_HPP__
#define __Q_JULIA_WORKER_HPP__

// Qt Libraries
#include <QImage>
#include <QObject>

// Custom Libraries
#include "Utl.hpp"

namespace utl { class HexFrameData; }

class QJuliaWorker : public QObject
{
	Q_OBJECT
	
	private:
	
		static constexpr auto 				ITERATION_MAX = 1'500u;
		
		static QRgb					ComputeColor(QRgb, QRgb, QRgb, QRgb, QRgb, QRgb, QRgb, QRgb, QRgb);
		static QRgb					DetermineColor(quint16);
		static QRgb					GetColor(QRgb, QRgb, utl::FloatingType);
		
		std::vector<quint16>				escapeResults;
		
		QImage						biggerImage;
		QImage						finalImage;
		
		utl::ComplexType				coeffA;
		utl::ComplexType				coeffB;
		utl::ComplexType				coeffC;
		utl::ComplexType				topLeftPoint;
		
		utl::FloatingType				heightStep = 0_f;
		utl::FloatingType				widthStep = 0_f;
		utl::FloatingType				escapeRadius = 0_f;
		
		quint32						numberOfColumns = 0u;
		quint32						numberOfRows = 0u;
		
		quint32						biggerNumberOfColumns = 0u;
		quint32						biggerNumberOfRows = 0u;
		
		quint32						coreId = compl(0u);
		quint32						frameId = compl(0u);
		
		quint16						evaluatePoint(const utl::ComplexType&) const;
		inline utl::ComplexType				juliaFunction(const utl::ComplexType&) const;
		inline void					runLoop(void);
		bool						saveImage(void);
		void						setUpLoop(const utl::HexFrameData&);
	
	public:
	
								QJuliaWorker(quint32, quint32, quint32);
	
	public slots:
	
		void						computeFrame(const utl::HexFrameData&);
		void						pinThreadToCore(void);
	
	signals:
					
		void						doneWorking(void);
		void						failedToUseCore(quint32);
		void						readyToWork(void);
};

utl::ComplexType QJuliaWorker::juliaFunction(const utl::ComplexType& z) const
{
	return z*(QJuliaWorker::coeffA*z + QJuliaWorker::coeffB) + QJuliaWorker::coeffC;
}

void QJuliaWorker::runLoop(void)
{
	auto it = QJuliaWorker::escapeResults.begin();

	for (auto r = 0u; r < QJuliaWorker::biggerNumberOfRows; ++r)
	{
		const auto yValue = QJuliaWorker::topLeftPoint.imag() - QJuliaWorker::heightStep*static_cast<utl::FloatingType>(r);
		auto keepTrying = (std::abs(yValue) < QJuliaWorker::escapeRadius);
		auto diskEntered = false;
		
		for (auto c = 0u; c < QJuliaWorker::biggerNumberOfColumns; ++c, ++it)
		{
			if (keepTrying)
			{
				const auto xValue = QJuliaWorker::topLeftPoint.real() + QJuliaWorker::widthStep*static_cast<utl::FloatingType>(c);
				
				if (std::abs(xValue) < QJuliaWorker::escapeRadius)
				{
					const auto startingPoint = utl::ComplexType(xValue, yValue);
					const auto result = QJuliaWorker::evaluatePoint(startingPoint);
					
					*it = result;
					
					if (result > 0u)
						diskEntered = true;
					else if (diskEntered)
						keepTrying = false;
					
					continue;
				}
			}
			
			*it = 0u;
		}	
	}
}

#endif
