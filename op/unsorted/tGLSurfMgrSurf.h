//	tGLSurfMgrSurf.h: tGLSurfMgrSurf, the system memory surface tGLSurfMgr creates (name from
//	RTTI).

#ifndef tGLSurfMgrSurf_h
#define tGLSurfMgrSurf_h 1

#include "unsorted/tSysMemSurf.h"

// The vtable is 0x007b9300 (23 slots: tSysMemSurf's 22 and one added).
class tGLSurfMgrSurf : public tSysMemSurf
{
public:
	tGLSurfMgrSurf( const tGLPixFmt &format, unsigned int width, unsigned int height );
	virtual ~tGLSurfMgrSurf();    // +0x00 0x006a7a20, the body is 0x006a7a40

	// Slot 22, 0x006a7ab0. The constructor holds an inlined copy.
	virtual unsigned char mSetSurfaceDesc( const tGLPixFmt &format, unsigned int width, unsigned int height, long pitch, void *bits );

	void *field_0064;    // the pixels this surface owns, or null
};

#endif // tGLSurfMgrSurf_h
