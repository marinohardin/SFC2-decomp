//	tD3DViewSurfMgr.h: tD3DViewSurfMgr, the Direct3D view's surface manager (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tD3DViewSurfMgr_h
#define tD3DViewSurfMgr_h 1

#include "unsorted/tGLSurfMgr.h"

// The vtable is 0x007b8ee4 (17 slots). Slots 0 to 4 are the base class tGLSurfMgr's own. The
// overrides and their signatures are the SDK library's symbols at those slots. Slot +0x34
// (mIsSwapComplete) and +0x3c (mIsCopyComplete) share one body, 0x0069f240; mGetFrontBuffer
// (0x0069f210), mGetBackBuffer (0x0064d870) and mInitFullScreenFlipping (0x006b3340) are bodies
// the linker shares with other classes.
// The destructor is protected and not virtual (SDK symbol of 0x0069f350).
class tD3DViewSurfMgr : public tGLSurfMgr {
public:
	virtual unsigned char mEnumDispModes(unsigned char (*)(int, int, int, void *), void *);    // +0x14 0x0069f1a0
	virtual unsigned char mInitFullScreenFlipping(unsigned int, unsigned int, unsigned int, void *, void *, unsigned int);    // +0x18 0x006b3340
	virtual unsigned char mInitFullScreenBitBlt(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void *, void *);    // +0x1c 0x0069f1b0
	virtual unsigned char mInitWindowed(unsigned int, unsigned int, unsigned int, void *, void *);    // +0x20 0x0069f1c0
	virtual void mDone();    // +0x24 0x0069f1d0
	virtual tGLSurface *mGetFrontBuffer();    // +0x28 0x0069f210
	virtual tGLSurface *mGetBackBuffer();    // +0x2c 0x0064d870
	virtual unsigned char mSwapBuffers(unsigned char);    // +0x30 0x0069f220
	virtual unsigned char mIsSwapComplete();    // +0x34 0x0069f240
	virtual unsigned char mCopyToFront(const tGLRectI &, const tGLRectI &, tGLSurface *, unsigned char);    // +0x38 0x0069f230
	virtual unsigned char mIsCopyComplete();    // +0x3c 0x0069f240
	virtual tGLSurface *mCreateSurface(const tGLPixFmt &, unsigned int, unsigned int, unsigned char);    // +0x40 0x0069d080

protected:
	tD3DViewSurfMgr();    // inline in unsorted/tD3DViewMgr.cpp
	~tD3DViewSurfMgr();    // 0x0069f350, inline in unsorted/tD3DViewMgr.cpp

	// ~tD3DViewMgr (0x0069f2a0) destroys the manager it holds at +0x3c10.
	friend class tD3DViewMgr;

public:
	void *field_000c;    // the DirectDraw interface the view gives the manager
	tGLSurface *field_0010;    // the front buffer
	tGLSurface *field_0014;    // the back buffer
};

// HYPOTHESIS: the size is the end of the last word the destructor touches.
typedef char tD3DViewSurfMgr_size_is_0x18[ sizeof( tD3DViewSurfMgr ) == 0x18 ? 1 : -1 ];
typedef char tD3DViewSurfMgr_field_000c_is_0xc[ offsetof( tD3DViewSurfMgr, field_000c ) == 0xc ? 1 : -1 ];
typedef char tD3DViewSurfMgr_field_0014_is_0x14[ offsetof( tD3DViewSurfMgr, field_0014 ) == 0x14 ? 1 : -1 ];

#endif
