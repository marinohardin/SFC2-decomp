//	tGLSurfMgr.h: tGLSurfMgr, the base of the surface managers (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tGLSurfMgr_h
#define tGLSurfMgr_h 1

#include <stddef.h>

class tGLPixFmt;
class tGLSurface;
struct tGLRectI;

// The 17 slots are those of the three derived managers' vtables: tDDSurfMgr's 0x007b9820,
// tGDISurfMgr's 0x007b97d8 and tD3DViewSurfMgr's 0x007b8ee4. Names and signatures are the SDK
// library's symbols: of this class at the slots with an address below, of the derived classes'
// overrides at the others.
// HYPOTHESIS: the slots no tGLSurfMgr symbol names are pure. The executable holds no vtable of
// this class, so nothing there tells a pure slot from an empty one.
class tGLSurfMgr
{
protected:
	virtual void mTrueRelease();    // +0x00 0x0069f160

public:
	// The values are not named by any symbol. Stored in field_0004: 0 when the manager is
	// ready, 3 by the constructors.
	enum eErrCode
	{
	};

	virtual int mAddRef();    // +0x04 0x0069f170
	virtual tGLSurfMgr *mDispose();    // +0x08 0x0069f180
	virtual int mRelease();    // +0x0c 0x006a7b00, calls mTrueRelease when the count reaches 0
	virtual eErrCode mGetErrorCode();    // +0x10 0x006454b0
	virtual unsigned char mEnumDispModes( unsigned char (*)( int, int, int, void * ), void * ) = 0;    // +0x14
	virtual unsigned char mInitFullScreenFlipping( unsigned int, unsigned int, unsigned int, void *, void *, unsigned int ) = 0;    // +0x18
	virtual unsigned char mInitFullScreenBitBlt( unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void *, void * ) = 0;    // +0x1c
	virtual unsigned char mInitWindowed( unsigned int, unsigned int, unsigned int, void *, void * ) = 0;    // +0x20
	virtual void mDone();    // +0x24 0x006c9980, an empty body the linker shares
	virtual tGLSurface *mGetFrontBuffer() = 0;    // +0x28
	virtual tGLSurface *mGetBackBuffer() = 0;    // +0x2c
	virtual unsigned char mSwapBuffers( unsigned char ) = 0;    // +0x30
	virtual unsigned char mIsSwapComplete() = 0;    // +0x34
	virtual unsigned char mCopyToFront( const tGLRectI &, const tGLRectI &, tGLSurface *, unsigned char ) = 0;    // +0x38
	virtual unsigned char mIsCopyComplete() = 0;    // +0x3c
	virtual tGLSurface *mCreateSurface( const tGLPixFmt &, unsigned int, unsigned int, unsigned char );    // +0x40 0x006a7b20

	// The error code the initializers and mCreateSurface leave (4 when an allocation fails).
	int field_0004;
	// The reference count.
	int field_0008;

protected:
	// Both creators (0x006b3260, 0x006b4fe0) store these two words before the derived vtable.
	tGLSurfMgr() : field_0004( 3 ), field_0008( 0 ) {}
};

typedef char tGLSurfMgr_size_is_0xc[ sizeof( tGLSurfMgr ) == 0xc ? 1 : -1 ];
typedef char tGLSurfMgr_field_0008_is_0x8[ offsetof( tGLSurfMgr, field_0008 ) == 0x8 ? 1 : -1 ];

#endif // tGLSurfMgr_h
