//	tSysMemSurf.h: tSysMemSurf, a surface over pixels in system memory (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tSysMemSurf_h
#define tSysMemSurf_h 1

#include <stddef.h>

#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLSurface.h"

// The vtable is 0x007b9164 (22 slots: tGLSurface's 21 and one added). Names and signatures are the
// SDK library's symbols at the addresses below. The base is tGLSurface (RTTI; the constructor and
// the destructor store its vtable, 0x007b91c0).
class tSysMemSurf : public tGLSurface
{
public:
	tSysMemSurf();    // 0x006a2a00
	virtual ~tSysMemSurf();    // +0x00 0x006a2aa0, the body is 0x006a2c90

	virtual int mAddRef();    // +0x04 0x006b32c0
	virtual int mRelease();    // +0x08 0x006a2ae0
	virtual const tGLPixFmt &mGetPixFmt();    // +0x0c 0x006b32d0
	virtual const tGLRectI &mGetBounds();    // +0x10 0x006b32e0
	virtual unsigned char mIsVideoMemory();    // +0x14 0x00673900
	virtual void *mGetOSSpecificPtr();    // +0x18 0x0069f470
	virtual unsigned char mLock();    // +0x1c 0x006a2ac0
	virtual unsigned char mUnlock();    // +0x20 0x006a2b00
	virtual int mGetLockCnt();    // +0x24 0x006b3310
	virtual long mGetPitch();    // +0x28 0x006b3320
	virtual void *mGetBitsPtr();    // +0x2c 0x006b3330
	virtual unsigned char mIsLost();    // +0x30 0x00673900
	virtual unsigned char mRestore();    // +0x34 0x00673940
	virtual const tGLRgbQuad *mGetPalette();    // +0x38 0x006a2cf0
	virtual unsigned char mSetPaletteEntries( unsigned long start, unsigned long count, const tGLRgbQuad *entries );    // +0x3c 0x006a2d00
	virtual unsigned char mGetPaletteEntries( unsigned long start, unsigned long count, tGLRgbQuad *entries );    // +0x40 0x006a2d50
	// The pixels stay the caller's. The palette is copied, 256 colours at most.
	virtual unsigned char mSetSurfaceDesc( const tGLPixFmt &format, unsigned int width, unsigned int height, long pitch, void *bits, const tGLRgbQuad *palette, unsigned int count );    // +0x54 0x006a2b20

	int field_0004;    // the reference count, 1 from the constructor
	long field_0008[4];    // the bounds: 0, 0, width, height
	tGLPixFmt field_0018;
	int field_0054;    // the lock count
	void *field_0058;    // the pixels
	long field_005c;    // the pitch
	tGLRgbQuad *field_0060;    // 256 colours for the palette format, else null; the destructor frees it
};

// The derived tGLSurfMgrSurf and tBmpSurf keep their own first member at +0x64.
typedef char tSysMemSurf_size_is_0x64[ sizeof( tSysMemSurf ) == 0x64 ? 1 : -1 ];
typedef char tSysMemSurf_field_0018_is_0x18[ offsetof( tSysMemSurf, field_0018 ) == 0x18 ? 1 : -1 ];
typedef char tSysMemSurf_field_0054_is_0x54[ offsetof( tSysMemSurf, field_0054 ) == 0x54 ? 1 : -1 ];
typedef char tSysMemSurf_field_0060_is_0x60[ offsetof( tSysMemSurf, field_0060 ) == 0x60 ? 1 : -1 ];

#endif // tSysMemSurf_h
