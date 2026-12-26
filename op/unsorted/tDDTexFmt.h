//	tDDTexFmt.h: tDDTexFmt, a DirectDraw texture format, a node of tD3DViewMgr's list of them.
//	Evidence:  RTTI (tDDTexFmt: tDDPixFmt: tGLPixFmt), vftable 0x007b936c (tDDPixFmt's two slots).

#ifndef tDDTexFmt_h
#define tDDTexFmt_h 1

#include <windows.h>

#include "unsorted/tDDSurface.h"

// Size 0x60, the allocation at 0x006a86a9. The SDK library's symbols name the deleting destructor
// and the destructor (??_GtDDTexFmt@@UAEPAXI@Z at 0x006a6e90, ??1tDDTexFmt@@UAE@XZ at 0x006a8730);
// tDDPixFmt's have the same bodies.
class tDDTexFmt : public tDDPixFmt
{
public:
	tDDTexFmt() {}
	// HYPOTHESIS: the parameters; 0x006a85f0 expands it twice.
	tDDTexFmt( const DDPIXELFORMAT &format, tDDTexFmt *next )
	{
		field_5c = next;
		mSetFormat( format );
		field_3c = format;
	}
	virtual ~tDDTexFmt();

	DDPIXELFORMAT	field_3c;	// the format as DirectDraw gave it
	tDDTexFmt		*field_5c;	// the next one in the list
};

// The original expands this in 0x006a85f0; unsorted/tDDTexFmt.cpp emits the copy.
// FUNCTION: STARFLEETOP 0x006a6e90
// FUNCTION: STARFLEETOP 0x006a8730
inline tDDTexFmt::~tDDTexFmt()
{
}

typedef char tDDTexFmt_size_is_0x60[ sizeof( tDDTexFmt ) == 0x60 ? 1 : -1 ];

#endif // tDDTexFmt_h
