//	tGLSurfMgrSurf.h: tGLSurfMgrSurf, the system memory surface tGLSurfMgr creates (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tGLSurfMgrSurf_h
#define tGLSurfMgrSurf_h 1

#include <stddef.h>

#include "unsorted/tSysMemSurf.h"

// The vtable is 0x007b9300 (23 slots: tSysMemSurf's 22 and one added). Names and signatures are the
// SDK library's symbols at the addresses below.
class tGLSurfMgrSurf : public tSysMemSurf
{
public:
	// Allocates the pixels, rows padded to 4 bytes, and describes them to the surface.
	tGLSurfMgrSurf( const tGLPixFmt &format, unsigned int width, unsigned int height );    // 0x006a7950
	virtual ~tGLSurfMgrSurf();    // +0x00 0x006a7a20, the body is 0x006a7a40

	// Calls the base's with no palette and a count of 0x100, then frees field_0064 unless it is
	// the surface's pixels. The constructor holds an inlined copy.
	virtual unsigned char mSetSurfaceDesc( const tGLPixFmt &format, unsigned int width, unsigned int height, long pitch, void *bits );    // +0x58 0x006a7ab0

	void *field_0064;    // the pixels this surface owns, or null; the destructor frees them
};

// tGLSurfMgr::mCreateSurface (0x006a7b20) allocates 0x68 bytes.
typedef char tGLSurfMgrSurf_size_is_0x68[ sizeof( tGLSurfMgrSurf ) == 0x68 ? 1 : -1 ];
typedef char tGLSurfMgrSurf_field_0064_is_0x64[ offsetof( tGLSurfMgrSurf, field_0064 ) == 0x64 ? 1 : -1 ];

#endif // tGLSurfMgrSurf_h
