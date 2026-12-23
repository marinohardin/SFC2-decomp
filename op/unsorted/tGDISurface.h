//	tGDISurface.h: tGDISurface, a surface over a GDI bitmap (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tGDISurface_h
#define tGDISurface_h 1

#include <windows.h>
#include <stddef.h>

#include "unsorted/tGLPixFmt.h"

struct tGLRectI;

// The vtable is 0x007b9780 (21 slots). Names and signatures are the SDK library's symbols at the
// addresses below.
// The class derives from tGLSurface (RTTI; the constructor and the destructor store that class's
// vtable, 0x007b91c0). The base is not declared here because no header declares it yet: slots 17
// to 20 (0x006a12a0, 0x006a13c0, 0x006a1770, 0x006a2620) are the base's own functions and are left
// out, and the destructor lacks its last store until the base is there.
class tGDISurface
{
protected:
	// The bitmap, its format, width, height, pitch and pixels.
	tGDISurface( HBITMAP bitmap, const tGLPixFmt &format, unsigned int width, unsigned int height, long pitch, void *bits );    // 0x006b2520
	virtual ~tGDISurface();    // +0x00 0x006b26a0, the body is 0x006b26c0

	// tGDISurfMgr::mCreateSurface (0x006b2e40) constructs one.
	friend class tGDISurfMgr;

public:
	virtual int mAddRef();    // +0x04 0x006b32c0
	virtual int mRelease();    // +0x08 0x006a2ae0
	virtual const tGLPixFmt &mGetPixFmt();    // +0x0c 0x006b32d0
	virtual const tGLRectI &mGetBounds();    // +0x10 0x006b32e0
	virtual unsigned char mIsVideoMemory();    // +0x14 0x00673900
	virtual void *mGetOSSpecificPtr();    // +0x18 0x006b32f0
	virtual unsigned char mLock();    // +0x1c 0x006b3300
	virtual unsigned char mUnlock();    // +0x20 0x006a2b00
	virtual int mGetLockCnt();    // +0x24 0x006b3310
	virtual long mGetPitch();    // +0x28 0x006b3320
	virtual void *mGetBitsPtr();    // +0x2c 0x006b3330
	virtual unsigned char mIsLost();    // +0x30 0x00673900
	virtual unsigned char mRestore();    // +0x34 0x00673940
	virtual const tGLRgbQuad *mGetPalette();    // +0x38 0x006b2710
	virtual unsigned char mSetPaletteEntries( unsigned long start, unsigned long count, const tGLRgbQuad *entries );    // +0x3c 0x006b2720
	virtual unsigned char mGetPaletteEntries( unsigned long start, unsigned long count, tGLRgbQuad *entries );    // +0x40 0x006b27c0

	int field_0004;    // the reference count, 1 from the constructor
	long field_0008[4];    // the bounds: 0, 0, width, height (mGetBounds returns them)
	tGLPixFmt field_0018;    // mGetPixFmt returns it
	int field_0054;    // the lock count
	void *field_0058;    // the pixels, handed out while locked
	long field_005c;    // the pitch, handed out while locked
	HBITMAP field_0060;    // the destructor deletes it
	tGLRgbQuad *field_0064;    // 256 colours for the palette format, else null
	HDC field_0068;    // a memory context for the colour table; the destructor deletes it
};

// tGDISurfMgr::mCreateSurface allocates 0x6c bytes.
typedef char tGDISurface_size_is_0x6c[ sizeof( tGDISurface ) == 0x6c ? 1 : -1 ];
typedef char tGDISurface_field_0018_is_0x18[ offsetof( tGDISurface, field_0018 ) == 0x18 ? 1 : -1 ];
typedef char tGDISurface_field_0054_is_0x54[ offsetof( tGDISurface, field_0054 ) == 0x54 ? 1 : -1 ];
typedef char tGDISurface_field_0068_is_0x68[ offsetof( tGDISurface, field_0068 ) == 0x68 ? 1 : -1 ];

#endif // tGDISurface_h
