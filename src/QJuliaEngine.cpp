// Standard Libraries
#include <cmath>
#include <iostream>

// Qt Libraries
#include <QThread>

// Custom Libraries
#include "inc/HexFrameData.hpp"
#include "inc/QJuliaEngine.hpp"
#include "inc/QJuliaWorker.hpp"

QJuliaEngine::QJuliaEngine(QObject* parent) : QObject(parent)
{
}

void QJuliaEngine::assembleVideo()
{
	std::cout << "Work is done." << std::endl;
}

void QJuliaEngine::assignFirstFrame(void)
{
	QJuliaEngine::assignFrame( QObject::sender() );
}

void QJuliaEngine::assignFrame(QObject* sender)
{
	if (QJuliaEngine::currentFrame > QJuliaEngine::finalFrame)
	{
		sender->thread()->quit();
		
		if (QJuliaEngine::numberOfComputedFrames == QJuliaEngine::currentFrame)
			QJuliaEngine::assembleVideo();
	}
	else
	{
		if (QJuliaEngine::fragments.size() > 1u and QJuliaEngine::fragments.front().endingFrame <= QJuliaEngine::currentFrame)
			QJuliaEngine::fragments.pop_front();
		
		const auto& currentFragment = QJuliaEngine::fragments.front();
		
		const auto diff = currentFragment.endingFrame - currentFragment.startingFrame;
		const auto prog = QJuliaEngine::currentFrame - currentFragment.startingFrame;
		const auto ratio = static_cast<utl::FloatingType>(prog)/static_cast<utl::FloatingType>(diff);
		
		const auto currentWidth = currentFragment.startingWidth + (currentFragment.endingWidth - currentFragment.startingWidth)*ratio;
		const auto currentHeight = currentWidth*QJuliaEngine::resolutionRatio;
		const auto currentCenter = currentFragment.startingCenter + (currentFragment.endingCenter - currentFragment.startingCenter)*ratio;
		
		const auto worker = static_cast<QJuliaWorker*>(sender);
		auto newFrameData = utl::HexFrameData(QJuliaEngine::currentFrame, currentHeight, currentWidth);
		
		newFrameData.coeffA = QJuliaEngine::getCoeffA();
		newFrameData.coeffB = QJuliaEngine::getCoeffB();
		newFrameData.coeffC = QJuliaEngine::getCoeffC();
		newFrameData.topLeftCorner = currentCenter + utl::ComplexType(-currentWidth/2_f, currentHeight/2_f);
		
		QMetaObject::invokeMethod(worker, &QJuliaWorker::computeFrame, newFrameData);
		++QJuliaEngine::currentFrame;
	}
}

void QJuliaEngine::assignNewFrame(void)
{
	++QJuliaEngine::numberOfComputedFrames;
	std::cout << "Frames finished: " << QJuliaEngine::numberOfComputedFrames << std::endl;
	
	QJuliaEngine::assignFrame( QObject::sender() );
}

void QJuliaEngine::compute(void)
{
	emit QJuliaEngine::kickoff();
}

void QJuliaEngine::fireWorker(quint32 coreId)
{
	std::cout << "Failed to use core " << coreId << '.' << std::endl;
	
	QObject::sender()->thread()->quit();
}

utl::ComplexType QJuliaEngine::getCoeffA(void) const
{
	return 1_r;
}

utl::ComplexType QJuliaEngine::getCoeffB(void) const
{
	const auto t = static_cast<utl::FloatingType>(currentFrame)/static_cast<utl::FloatingType>(finalFrame);
	const auto z = utl::ComplexType(0_f, 2_f*utl::PI_VALUE*t);
	
	return std::exp(z);
}

utl::ComplexType QJuliaEngine::getCoeffC(void) const
{
	const auto t = static_cast<utl::FloatingType>(currentFrame)/static_cast<utl::FloatingType>(finalFrame);
	const auto z = utl::ComplexType(0_f, 2_f*utl::PI_VALUE*t);
	
	return std::cos(10_f*utl::PI_VALUE*t)*std::exp(z);
}

void QJuliaEngine::setUpCore(quint32 coreId)
{
	const auto newThread = new QThread();
	const auto newWorker = new QJuliaWorker(QJuliaEngine::width, QJuliaEngine::height, coreId);
	const auto success = newWorker->moveToThread(newThread);
	
	if (success)
	{
		newThread->start();
		
		QObject::connect(newThread,	&QThread::finished,		newThread,	&QObject::deleteLater,			Qt::SingleShotConnection);
		QObject::connect(newThread,	&QThread::finished,		newWorker,	&QObject::deleteLater,			Qt::SingleShotConnection);
		QObject::connect(this,		&QJuliaEngine::kickoff,		newWorker,	&QJuliaWorker::pinThreadToCore,		Qt::SingleShotConnection);
		QObject::connect(newWorker,	&QJuliaWorker::failedToUseCore,	this,		&QJuliaEngine::fireWorker,		Qt::SingleShotConnection);
		QObject::connect(newWorker,	&QJuliaWorker::readyToWork,	this,		&QJuliaEngine::assignFirstFrame,	Qt::SingleShotConnection);
		QObject::connect(newWorker,	&QJuliaWorker::doneWorking,	this,		&QJuliaEngine::assignNewFrame);
	}
	else
	{
		const auto workerName = std::string(coreId != compl(0u) ? "worker (core " + std::to_string(coreId) + ')' : "default worker");
		const auto message = "Failed to move " + workerName + " to new thread.";
		
		std::cout << message << std::endl;
	
		newThread->deleteLater();
		newWorker->deleteLater();
	}
}
