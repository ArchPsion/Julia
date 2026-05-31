#ifndef __Q_JULIA_ENGINE_HPP__
#define __Q_JULIA_ENGINE_HPP__

// Standard Libraries
#include <vector>

// Qt Libraries
#include <QObject>

// Custom Libraries
#include "HexMovieFragment.hpp"

class QJuliaEngine : public QObject
{
	Q_OBJECT
	
	private:
	
		std::list<utl::HexMovieFragment>	fragments;
		utl::FloatingType			resolutionRatio		= 0_f;
		
		quint32					currentFrame		= 0u;
		quint32					finalFrame		= 0u;
		quint32					numberOfComputedFrames	= 0u;
	
		quint32					duration 		= 0u;
		quint32					fps			= 0u;
		quint32					height			= 0u;
		quint32					width			= 0u;
		
		utl::ComplexType			getCoeffA(void) const;
		utl::ComplexType			getCoeffB(void) const;
		utl::ComplexType			getCoeffC(void) const;
	
		void					assembleVideo(void);
		void					assignFrame(QObject*);
		void					setUpCore(quint32 = compl(0u));
		
	private slots:
	
		void					assignFirstFrame(void);
		void					assignNewFrame(void);
		void					fireWorker(quint32);
	
	public:
	
							QJuliaEngine(QObject*);
		
		void					compute(void);
		inline void				setUpCores(const std::vector<quint32>&);
		inline void				setUpFragments(const std::vector<utl::ComplexType>&, const std::vector<utl::FloatingType>&, const std::vector<utl::FloatingType>&);
		inline void				setUpVideo(quint32, quint32, quint32, quint32);
	
	signals:
	
		void					kickoff(void);
};

void QJuliaEngine::setUpCores(const std::vector<quint32>& cores)
{
	if (cores.empty())
		return QJuliaEngine::setUpCore();
	
	for (const auto& coreId : cores)
		QJuliaEngine::setUpCore(coreId);
}

void QJuliaEngine::setUpFragments(const std::vector<utl::ComplexType>& centers, const std::vector<utl::FloatingType>& widths, const std::vector<utl::FloatingType>& times)
{
	const auto numberOfElements = centers.size();
	
	if (numberOfElements < 1u)
		return;
	
	if (times.size() != numberOfElements)
		return;
	
	if (widths.size() != numberOfElements)
		return;
	
	auto oldCenter = centers.cbegin();
	auto oldWidth = widths.cbegin();
	
	if (numberOfElements < 2u)
	{
		QJuliaEngine::fragments.clear();
		auto& fragment = QJuliaEngine::fragments.emplace_front(0u,  QJuliaEngine::finalFrame);
		
		fragment.startingCenter	= *oldCenter;
		fragment.endingCenter	= *oldCenter;
		
		fragment.startingWidth	= *oldWidth;
		fragment.endingWidth	= *oldWidth;
		
		return;
	}
	
	auto newFragments = std::list<utl::HexMovieFragment>();
	auto oldFrame = compl(0u);
	
	auto newCenter = oldCenter++;
	auto newWidth = oldWidth++;
	
	for (const auto& time : times)
	{
		if (oldFrame == compl(0u))
		{
			oldFrame = 0u;
			continue;
		}
		
		const auto timing	= static_cast<utl::FloatingType>(QJuliaEngine::fps)*time;
		const auto newFrame	= static_cast<quint32>(timing + 0.5_f);
		
		if (oldFrame >= newFrame)
			return;
		
		auto& fragment = QJuliaEngine::fragments.emplace_back(oldFrame, newFrame);
		
		fragment.startingCenter	= *oldCenter++;
		fragment.endingCenter	= *newCenter++;
		
		fragment.startingWidth	= *oldWidth++;
		fragment.endingWidth	= *newWidth++;
		
		oldFrame		= newFrame;
	}
	
	QJuliaEngine::fragments.swap(newFragments);
}

void QJuliaEngine::setUpVideo(quint32 d, quint32 f, quint32 h, quint32 w)
{
	QJuliaEngine::duration	= d;
	QJuliaEngine::fps	= f;
	QJuliaEngine::height	= h;
	QJuliaEngine::width	= w;
	
	QJuliaEngine::currentFrame		= 0u;
	QJuliaEngine::finalFrame		= d*f;
	QJuliaEngine::numberOfComputedFrames	= 0u;
	
	QJuliaEngine::resolutionRatio = static_cast<utl::FloatingType>(h)/static_cast<utl::FloatingType>(w);
}

#endif
