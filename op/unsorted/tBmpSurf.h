#ifndef TBMPSURF_H
#define TBMPSURF_H

#include <stddef.h>

#include "unsorted/tSysMemSurf.h"

// The class name is the exe's RTTI (.?AVtBmpSurf@@).
// A surface over a locked tTexBmp's pixels. Size 0x6c: tSFCTexMgrEx::vfunction4 reserves that much
// for one on the stack, and the constructor's last field is the byte at +0x68.
// The constructor (0x006a4690) and the destructor (0x006a4710) call tSysMemSurf's (0x006a2a00,
// 0x006a2c90), so it is the base; its part ends at +0x63.
class tTexBmp;

class tBmpSurf : public tSysMemSurf
{
public:
	tBmpSurf( tTexBmp &bmp );
	virtual ~tBmpSurf();
	// Slot 22 of the vtable 0x007b9218, the only one tBmpSurf adds to tSysMemSurf's 22. Describes
	// the bitmap's pixels to the surface and keeps the bitmap locked.
	virtual unsigned char mSetSurfaceDesc( tTexBmp &bmp );    // 0x006a4770

	tTexBmp	*field_64;			// the bitmap the surface holds locked, or 0
	unsigned char	field_68;	// 1 when the destructor unlocks field_64
	char	pad69[3];
};

typedef char tBmpSurf_size_is_0x6c[ sizeof( tBmpSurf ) == 0x6c ? 1 : -1 ];
typedef char tBmpSurf_field_64_is_0x64[ offsetof( tBmpSurf, field_64 ) == 0x64 ? 1 : -1 ];

#endif
