//	fn_00919f00_object.h: the class of the static object at 0x00919f00, the off-screen icon grid.
// Evidence:  page (no RTTI of its own; original name and file unknown)

#ifndef fn_00919f00_object_h
#define fn_00919f00_object_h 1

#include "unsorted/tGLSprite.h"
#include "Tiger/tUniFont.h"

class tGLSurface;

// HYPOTHESIS: the layout: 0x004b64b4 loads the sprite at +0 from a bitmap and stores three packed
// colours from +0x74; between them the constructor (0x004b63c2) builds a tUniFont (0x14 bytes).
class fn_00919f00_object
{
public:
	fn_00919f00_object();
	~fn_00919f00_object();

	void fn_004b6642();
	void fn_004b64b4( tGLSurface *surface );

	tGLSprite	field_00;	// 0x004b63c2 and 0x004b6463 construct and destroy these two
	tUniFont	field_60;
	unsigned long	field_74;	// 0x007a1688 in the surface's pixel format
	unsigned long	field_78;	// 0x007a1680
	unsigned long	field_7c;	// 0x007a1684
};

typedef char fn_00919f00_object_size_is_0x80[ sizeof( fn_00919f00_object ) == 0x80 ? 1 : -1 ];

#endif	// fn_00919f00_object_h
