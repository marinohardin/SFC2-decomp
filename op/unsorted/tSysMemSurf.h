//	tSysMemSurf.h: tSysMemSurf, a surface over pixels in system memory (name from RTTI).

#ifndef tSysMemSurf_h
#define tSysMemSurf_h 1

#include "unsorted/tGLPixFmt.h"

class tGLSurface;
struct tGLRectI;
struct tGLRgbQuad;

// The constructor (0x006a2a00) stores tGLSurface's vtable, builds a tGLPixFmt at +0x18, then
// stores this class's vtable 0x007b9164 (22 slots). Signatures are the SDK library's symbols.
// Slots 0 to 16 override tGLSurface's, 17 to 20 are tGLSurface's own, 21 is new: 0x006a2b20 is
// in this slot here and in the derived tBmpSurf (0x007b9218) and tGLSurfMgrSurf (0x007b9300),
// and tTexInfo (0x007b9724) overrides it with 0x006b20c0.
// Slots 1, 3 to 6 and 9 to 13 are short bodies the linker shares with other classes.
// The class derives from tGLSurface. The base is not declared here because no header has it yet:
// until then slots 17 to 20 only hold their places, and the constructor and the destructor lack
// their stores of the base's vtable.
class tSysMemSurf
{
public:
	tSysMemSurf();    // 0x006a2a00
	virtual ~tSysMemSurf();    // +0x00 0x006a2aa0, the body is 0x006a2c90
	virtual int mAddRef();    // +0x04 0x006b32c0
	virtual int mRelease();    // +0x08 0x006a2ae0
	virtual const tGLPixFmt& mGetPixFmt();    // +0x0c 0x006b32d0
	virtual const tGLRectI& mGetBounds();    // +0x10 0x006b32e0
	virtual unsigned char mIsVideoMemory();    // +0x14 0x00673900
	virtual void* mGetOSSpecificPtr();    // +0x18 0x0069f470
	virtual unsigned char mLock();    // +0x1c 0x006a2ac0
	virtual unsigned char mUnlock();    // +0x20 0x006a2b00
	virtual int mGetLockCnt();    // +0x24 0x006b3310
	virtual long mGetPitch();    // +0x28 0x006b3320
	virtual void* mGetBitsPtr();    // +0x2c 0x006b3330
	virtual unsigned char mIsLost();    // +0x30 0x00673900
	virtual unsigned char mRestore();    // +0x34 0x00673940
	virtual const tGLRgbQuad* mGetPalette();    // +0x38 0x006a2cf0
	virtual unsigned char mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries);    // +0x3c 0x006a2d00
	virtual unsigned char mGetPaletteEntries(unsigned long start, unsigned long count, tGLRgbQuad* entries);    // +0x40 0x006a2d50
	virtual unsigned long mRGBToNative(const tGLRgbQuad& color);    // +0x44 0x006a12a0, tGLSurface's
	virtual unsigned char mFillRect(unsigned int color, const tGLRectI* rect);    // +0x48 0x006a13c0, tGLSurface's
	virtual unsigned char mCopyBits(const tGLRectI& rect, tGLSurface* source, int x, int y);    // +0x4c 0x006a1770, tGLSurface's
	virtual unsigned char mBltTrans(const tGLRectI& rect, tGLSurface* source, int x, int y, unsigned int key);    // +0x50 0x006a2620, tGLSurface's
	virtual unsigned char mSetSurfaceDesc(const tGLPixFmt& format, unsigned int width, unsigned int height, long pitch, void* bits, const tGLRgbQuad* palette, unsigned int count);    // +0x54 0x006a2b20

	int field_04;    // the reference count: the constructor sets 1
	long field_08[4];    // a tGLRectI, the bounds: mSetSurfaceDesc stores 0, 0, width, height
	tGLPixFmt field_18;
	int field_54;    // the lock count (mLock, mUnlock)
	void* field_58;    // the pixels, which mGetBitsPtr returns while locked
	long field_5c;    // the pitch, which mGetPitch returns while locked
	tGLRgbQuad* field_60;    // 256 colours for the palette format, owned (0x006a2c90 frees it)
};

// The derived classes' own members start at 0x64 (tTexInfo in 0x006b2280, tGLSurfMgrSurf in
// 0x006a7950), and the global at 0x00c68ba8 ends before the one at 0x00c68c10.
typedef char tSysMemSurf_size_is_0x64[ sizeof( tSysMemSurf ) == 0x64 ? 1 : -1 ];

#endif // tSysMemSurf_h
