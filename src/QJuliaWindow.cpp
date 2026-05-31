// Custom Libraries
#include <algorithm>

// Qt Libraries
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpressionValidator>

// Custom Libraries
#include "inc/QJuliaEngine.hpp"
#include "inc/QJuliaWindow.hpp"

QJuliaWindow::QJuliaWindow(void)
{
	QJuliaWindow::juliaEngine = new QJuliaEngine(this);
	const auto mainWidget = new QWidget();
	
	QMainWindow::setCentralWidget(mainWidget);
	QMainWindow::setWindowTitle("Julia Set Renderer");
	
	const auto coreLabel = new QLabel("Cores", mainWidget);
	const auto coreRegexp = QRegularExpression("([1-9]?[0-9])( [1-9]?[0-9])*");
	const auto coreValidator = new QRegularExpressionValidator(coreRegexp, mainWidget);
	
	QJuliaWindow::coreEntry = new QLineEdit(mainWidget);
	QJuliaWindow::coreEntry->setPlaceholderText("");
	QJuliaWindow::coreEntry->setValidator(coreValidator);
	
	const auto durationLabel = new QLabel("Duration (s)", mainWidget);
	const auto durationRegexp = QRegularExpression("[1-9][0-9]{0,3}");
	const auto durationValidator = new QRegularExpressionValidator(durationRegexp, mainWidget);
	
	QJuliaWindow::durationEntry = new QLineEdit(mainWidget);
	QJuliaWindow::durationEntry->setPlaceholderText("1-9999");
	QJuliaWindow::durationEntry->setValidator(durationValidator);
	QJuliaWindow::durationEntry->setText("1");
	
	const auto frameRateLabel = new QLabel("FPS", mainWidget);
	const auto frameRateRegexp = QRegularExpression("([1-9][0-9]?|1[0-9][0-9]|2[0-3][0-9]|240)");
	const auto frameRateValidator = new QRegularExpressionValidator(frameRateRegexp, mainWidget);
	
	QJuliaWindow::frameRateEntry = new QLineEdit(mainWidget);
	QJuliaWindow::frameRateEntry->setPlaceholderText("1-240");
	QJuliaWindow::frameRateEntry->setValidator(frameRateValidator);
	QJuliaWindow::frameRateEntry->setText("120");
	
	const auto heightLabel = new QLabel("Height (px)", mainWidget);
	const auto widthLabel = new QLabel("Width (px)", mainWidget);
	
	const auto resolutionRegexp = QRegularExpression("[1-9][0-9]{0,3}");
	const auto resolutionValidator = new QRegularExpressionValidator(resolutionRegexp, mainWidget);
	
	QJuliaWindow::heightEntry = new QLineEdit(mainWidget);
	QJuliaWindow::heightEntry->setPlaceholderText("10-9999");
	QJuliaWindow::heightEntry->setValidator(resolutionValidator);
	QJuliaWindow::heightEntry->setText("1080");
	
	QJuliaWindow::widthEntry = new QLineEdit(mainWidget);
	QJuliaWindow::widthEntry->setPlaceholderText("10-9999");
	QJuliaWindow::widthEntry->setValidator(resolutionValidator);
	QJuliaWindow::widthEntry->setText("1920");
	
	for (const auto& lbl : { coreLabel, durationLabel, frameRateLabel, heightLabel, widthLabel })
		lbl->setAlignment(Qt::AlignCenter);
	
	for (const auto& entry : { QJuliaWindow::coreEntry, QJuliaWindow::durationEntry, QJuliaWindow::frameRateEntry, QJuliaWindow::heightEntry, QJuliaWindow::widthEntry })
		entry->setAlignment(Qt::AlignCenter);
	
	const auto button = new QPushButton("Compute", mainWidget);
	const auto grid = new QGridLayout();
	
	grid->addWidget(coreLabel,			0, 0);
	grid->addWidget(QJuliaWindow::coreEntry,	0, 1);
	grid->addWidget(durationLabel,			1, 0);
	grid->addWidget(QJuliaWindow::durationEntry,	1, 1);
	grid->addWidget(frameRateLabel,			2, 0);
	grid->addWidget(QJuliaWindow::frameRateEntry,	2, 1);
	grid->addWidget(heightLabel,			3, 0);
	grid->addWidget(QJuliaWindow::heightEntry,	3, 1);
	grid->addWidget(widthLabel,			4, 0);
	grid->addWidget(QJuliaWindow::widthEntry,	4, 1);
	grid->addWidget(button,				5, 0, 1, 2);
	
	mainWidget->setLayout(grid);
	
	QObject::connect(button, &QPushButton::clicked, this, &QJuliaWindow::compute);
}

void QJuliaWindow::compute(void)
{
	const auto coreNumbers = QJuliaWindow::coreEntry->text().split(" ", Qt::SkipEmptyParts);
	auto cores = std::vector<quint32>();
	
	for (const auto& str : coreNumbers)
		cores.push_back(str.toUInt());
	
	if (cores.size() > 1u)
	{
		std::sort(cores.begin(), cores.end());
		const auto badIt = std::unique(cores.begin(), cores.end());
		cores.erase(badIt, cores.end());
	}
	
	const auto duration	= durationEntry->text().toUInt();
	const auto fps		= frameRateEntry->text().toUInt();
	const auto height	= heightEntry->text().toUInt();
	const auto width	= widthEntry->text().toUInt();
	
	if (duration != 0u and fps != 0u and height >= 10u and width >= 10u)
	{	
		const auto centers = std::vector{ 0_r };
		const auto widths = std::vector{ 4_f };
		const auto times = std::vector{ 1_f };
		
		QJuliaWindow::juliaEngine->setUpVideo(duration, fps, height, width);
		QJuliaWindow::juliaEngine->setUpCores(cores);
		QJuliaWindow::juliaEngine->setUpFragments(centers, widths, times);
		
		QJuliaWindow::juliaEngine->compute();
	}
	else if (duration < 1u or fps < 1u)
		QMessageBox::information(this, "Incomplete data", "Please complete each entry before clicking the button.");
	else
		QMessageBox::information(this, "Bad resolution", "Make sure that the height and width are greater than 9.");
}