//	tGDISurfMgr.h: tGDISurfMgr, the surface manager that draws through GDI (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tGDISurfMgr_h
#define tGDISurfMgr_h 1

#include <windows.h>
#include <stddef.h>

class tGLPixFmt;
class tGLSurfMgr;
class tGLSurface;
struct tGLRectI;

// The vtable is 0x007b97d8 (17 slots, none added to tGLSurfMgr's). Names and signatures are the
// SDK library's symbols at the addresses below.
// The class derives from tGLSurfMgr (RTTI). The base is not declared here, because
// unsorted/tSfcApp3d.cpp holds the tree's one declaration of it (a stand-in with placeholder
// slots); until that moves to a header, the base's slots 1 to 4 and its two words are written out
// below, the slots under the base's own names.
class tGDISurfMgr
{
protected:
	virtual void mTrueRelease();    // +0x00 0x006b3200

public:
	// HYPOTHESIS: inline. The creator (0x006b3260) holds the constructor's stores, and
	// mTrueRelease the destructor's vtable store followed by mDone's instructions. The creator
	// stores the last two words after the vtable, so the constructor's body sets them.
	tGDISurfMgr() : field_0004( 3 ), field_0008( 0 ) { field_000c = 0; field_0010 = 0; }
	~tGDISurfMgr() { mDone(); }

	virtual int mAddRef();    // +0x04 0x0069f170
	virtual tGLSurfMgr *mDispose();    // +0x08 0x0069f180
	virtual int mRelease();    // +0x0c 0x006a7b00, calls mTrueRelease when the count reaches 0
	virtual int mGetErrorCode();    // +0x10 0x006454b0, returns field_0004 (an enum of tGLSurfMgr's)
	virtual unsigned char mEnumDispModes( unsigned char (*)( int, int, int, void * ), void * );    // +0x14 0x006b2860
	virtual unsigned char mInitFullScreenFlipping( unsigned int, unsigned int, unsigned int, void *, void *, unsigned int );    // +0x18 0x006b3340
	virtual unsigned char mInitFullScreenBitBlt( unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void *, void * );    // +0x1c 0x006b2890
	virtual unsigned char mInitWindowed( unsigned int, unsigned int, unsigned int, void *, void * );    // +0x20 0x006b2ad0
	virtual void mDone();    // +0x24 0x006b2b30, calls tGLSurfMgr::mDone (0x006c9980) first
	virtual tGLSurface *mGetFrontBuffer();    // +0x28 0x0069f470
	virtual tGLSurface *mGetBackBuffer();    // +0x2c 0x006b3350
	virtual unsigned char mSwapBuffers( unsigned char );    // +0x30 0x006b2b80
	virtual unsigned char mIsSwapComplete();    // +0x34 0x00673940
	virtual unsigned char mCopyToFront( const tGLRectI &, const tGLRectI &, tGLSurface *, unsigned char );    // +0x38 0x006b2c70
	virtual unsigned char mIsCopyComplete();    // +0x3c 0x00673940
	virtual tGLSurface *mCreateSurface( const tGLPixFmt &, unsigned int, unsigned int, unsigned char );    // +0x40 0x006b2e40

protected:
	unsigned char mInitBackBuffer( unsigned int, unsigned int, unsigned int );    // 0x006b29c0

	static HDC fMemDC;    // 0x00c7c5fc

public:
	// tGLSurfMgr's two words. The error code: 0 when the manager is ready, 3 from the constructor,
	// 4 when an allocation fails.
	int field_0004;
	// The reference count.
	int field_0008;

	tGLSurface *field_000c;   // the back buffer mInitBackBuffer creates and mDone releases
	HWND field_0010;    // the window mInitWindowed is given
	// HYPOTHESIS: a last word; the creator allocates 0x18 bytes and nothing stores this one.
	int field_0014;
};

typedef char tGDISurfMgr_size_is_0x18[ sizeof( tGDISurfMgr ) == 0x18 ? 1 : -1 ];
typedef char tGDISurfMgr_field_000c_is_0xc[ offsetof( tGDISurfMgr, field_000c ) == 0xc ? 1 : -1 ];
typedef char tGDISurfMgr_field_0010_is_0x10[ offsetof( tGDISurfMgr, field_0010 ) == 0x10 ? 1 : -1 ];

// 0x006b3260: the one manager (0x00c7c5f8), created on the first call, with a reference added.
tGLSurfMgr *dmpCreateGDISurfMgr();

#endif // tGDISurfMgr_h
