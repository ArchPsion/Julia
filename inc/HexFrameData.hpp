#ifndef __HEX_FRAME_DATA_HPP__
#define __HEX_FRAME_DATA_HPP__

// Qt Libraries
#include <QtTypes>

// Custom Libraries
#include "Utl.hpp"

namespace utl
{
	struct HexFrameData
	{
		utl::ComplexType			coeffA;
		utl::ComplexType			coeffB;
		utl::ComplexType			coeffC;
		utl::ComplexType			topLeftCorner;
		
		quint32					frameId = compl(0u);
		utl::FloatingType			height = 0_f;
		utl::FloatingType			width = 0_f;
		
		inline 					HexFrameData(quint32, utl::FloatingType, utl::FloatingType);
	};
	
	HexFrameData::HexFrameData(quint32 id, utl::FloatingType h, utl::FloatingType w) : frameId(id), height(h), width(w)
	{
	}
}

#endif
