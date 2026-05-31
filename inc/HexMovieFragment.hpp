#ifndef __HEX_MOVIE_FRAGMENT_HPP__
#define __HEX_MOVIE_FRAGMENT_HPP__

// Qt Libraries
#include <QtTypes>

// Custom Libraries
#include "Utl.hpp"

namespace utl
{
	struct HexMovieFragment
	{
		utl::ComplexType			startingCenter;
		utl::ComplexType			endingCenter;
		
		utl::FloatingType			startingWidth	= 0_f;
		utl::FloatingType			endingWidth	= 0_f;
		
		quint32					startingFrame	= 0u;
		quint32					endingFrame	= 0u;
		
		inline 					HexMovieFragment(quint32, quint32);
	};
	
	HexMovieFragment::HexMovieFragment(quint32 s, quint32 e) : startingFrame(s), endingFrame(e)
	{
	}
}

#endif
