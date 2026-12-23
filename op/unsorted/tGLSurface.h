//	tGLSurface.h: tGLSurface, the abstract drawing surface (name from RTTI).

#ifndef tGLSurface_h
#define tGLSurface_h 1

#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLRgbQuad.h"

// The vtable is 0x007b91c0, 21 slots: the deleting destructor (0x006a2a80), 16 pure slots
// (__purecall, 0x00737f86) and the four drawing methods. The pure slots take the names and
// signatures of the SDK library's symbols at the same slots of the derived classes' vtables
// (tDDSurface 0x007b929c, tSysMemSurf 0x007b9164, tGDISurface 0x007b9780).
// It has no members: each derived constructor stores this vtable and then builds its own members,
// tDDSurface's from +0x4 (0x006a6de0).
class tGLSurface
{
public:
	virtual ~tGLSurface();    // +0x00 0x006a2a80, the body is 0x006a2a70
	virtual int mAddRef() = 0;    // +0x04
	virtual int mRelease() = 0;    // +0x08
	virtual const tGLPixFmt& mGetPixFmt() = 0;    // +0x0c
	virtual const tGLRectI& mGetBounds() = 0;    // +0x10
	virtual unsigned char mIsVideoMemory() = 0;    // +0x14
	virtual void* mGetOSSpecificPtr() = 0;    // +0x18
	virtual unsigned char mLock() = 0;    // +0x1c
	virtual unsigned char mUnlock() = 0;    // +0x20
	virtual int mGetLockCnt() = 0;    // +0x24
	virtual long mGetPitch() = 0;    // +0x28
	virtual void* mGetBitsPtr() = 0;    // +0x2c
	virtual unsigned char mIsLost() = 0;    // +0x30
	virtual unsigned char mRestore() = 0;    // +0x34
	virtual const tGLRgbQuad* mGetPalette() = 0;    // +0x38
	virtual unsigned char mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries) = 0;    // +0x3c
	virtual unsigned char mGetPaletteEntries(unsigned long start, unsigned long count, tGLRgbQuad* entries) = 0;    // +0x40
	virtual unsigned long mRGBToNative(const tGLRgbQuad& color);    // +0x44 0x006a12a0
	virtual unsigned char mFillRect(unsigned int color, const tGLRectI* rect);    // +0x48 0x006a13c0
	virtual unsigned char mCopyBits(const tGLRectI& rect, tGLSurface* source, int x, int y);    // +0x4c 0x006a1770
	virtual unsigned char mBltTrans(const tGLRectI& rect, tGLSurface* source, int x, int y, unsigned int key);    // +0x50 0x006a2620
};

// Inline: the derived destructors hold it expanded (0x006a6eb0, 0x006a2c90, 0x006b26c0).
inline tGLSurface::~tGLSurface()
{
}

typedef char tGLSurface_size_is_0x4[ sizeof( tGLSurface ) == 0x4 ? 1 : -1 ];

#endif // tGLSurface_h
