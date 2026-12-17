//	tD3DViewSurfMgr.h: tD3DViewSurfMgr, the Direct3D view's surface manager (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tD3DViewSurfMgr_h
#define tD3DViewSurfMgr_h 1

class tDynamicMemoryFreeList;
class tGLPixFmt;
class tGLSurface;
struct tGLRectI;

// The vtable is 0x007b8ee4 (17 slots). Slots 0 to 4 are the base class tGLSurfMgr's own
// functions (SDK library symbols: mTrueRelease 0x0069f160, mAddRef 0x0069f170, mDispose
// 0x0069f180, mRelease 0x006a7b00, mGetErrorCode 0x006454b0), so the class derives from
// tGLSurfMgr. HYPOTHESIS: the base is not declared here, because unsorted/tSfcApp3d.cpp holds
// the tree's one declaration of tGLSurfMgr (a stand-in with placeholder slots); until that
// moves to a header, the base's five slots are placeholders and +0x18 is unnamed.
// The overrides and their signatures are the SDK library's symbols at those slots. Slot +0x34
// (mIsSwapComplete) and +0x3c (mIsCopyComplete) share one body, 0x0069f240; mGetFrontBuffer
// (0x0069f210) and mGetBackBuffer (0x0064d870) are bodies the linker shares with other classes.
// The destructor is protected and not virtual (SDK symbol of 0x0069f350).
// HYPOTHESIS: the members are the words the destructor (0x0069f350) writes and the two owned
// objects it releases at +0x10 and +0x14; their real class is unknown, and the call at vtable
// offset 8 is written against the one declared class with a slot there.
class tD3DViewSurfMgr {
public:
	virtual void vfunction1();    // +0x00 tGLSurfMgr::mTrueRelease
	virtual void vfunction2();    // +0x04 tGLSurfMgr::mAddRef
	virtual void vfunction3();    // +0x08 tGLSurfMgr::mDispose
	virtual void vfunction4();    // +0x0c tGLSurfMgr::mRelease
	virtual void vfunction5();    // +0x10 tGLSurfMgr::mGetErrorCode
	virtual unsigned char mEnumDispModes(unsigned char (*)(int, int, int, void *), void *);    // +0x14 0x0069f1a0
	virtual void vfunction7();    // +0x18 0x006b3340, no symbol names it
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
	~tD3DViewSurfMgr();    // 0x0069f350

	// ~tD3DViewMgr (0x0069f2a0) destroys the manager it holds at +0x3c10.
	friend class tD3DViewMgr;

public:
	long field_0x4;
	long field_0x8;
	long field_0xc;

	tDynamicMemoryFreeList *field_0x10;
	tDynamicMemoryFreeList *field_0x14;
};

// HYPOTHESIS: the size is the end of the last word the destructor touches.
typedef char tD3DViewSurfMgr_size_is_0x18[ sizeof( tD3DViewSurfMgr ) == 0x18 ? 1 : -1 ];
typedef char tD3DViewSurfMgr_field_0xc_is_0xc[ (int)&((tD3DViewSurfMgr *)0)->field_0xc == 0xc ? 1 : -1 ];
typedef char tD3DViewSurfMgr_field_0x14_is_0x14[ (int)&((tD3DViewSurfMgr *)0)->field_0x14 == 0x14 ? 1 : -1 ];

#endif
