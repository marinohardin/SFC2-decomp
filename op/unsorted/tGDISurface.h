//	tGDISurface.h: tGDISurface, a surface over a GDI bitmap (name from RTTI).

#ifndef tGDISurface_h
#define tGDISurface_h 1

#include "unsorted/tGLSurface.h"

struct HBITMAP__;
struct HDC__;

// The constructor (0x006b2520) stores tGLSurface's vtable, copies a tGLPixFmt to +0x18, then
// stores this class's vtable 0x007b9780 (21 slots; 17 to 20 are tGLSurface's own). Signatures and
// access are the SDK library's symbols (??0tGDISurface@@IAE@..., ??1tGDISurface@@MAE@XZ).
// The members to +0x5c are tSysMemSurf's in the same places, and the linker shares the short
// methods that read them; the constructor calls no base constructor but tGLSurface's inline one.
class tGDISurface : public tGLSurface
{
public:
	virtual int mAddRef();    // +0x04 0x006b32c0
	virtual int mRelease();    // +0x08 0x006a2ae0
	virtual const tGLPixFmt& mGetPixFmt();    // +0x0c 0x006b32d0
	virtual const tGLRectI& mGetBounds();    // +0x10 0x006b32e0
	virtual unsigned char mIsVideoMemory();    // +0x14 0x00673900
	virtual void* mGetOSSpecificPtr();    // +0x18 0x006b32f0
	virtual unsigned char mLock();    // +0x1c 0x006b3300
	virtual unsigned char mUnlock();    // +0x20 0x006a2b00
	virtual int mGetLockCnt();    // +0x24 0x006b3310
	virtual long mGetPitch();    // +0x28 0x006b3320
	virtual void* mGetBitsPtr();    // +0x2c 0x006b3330
	virtual unsigned char mIsLost();    // +0x30 0x00673900
	virtual unsigned char mRestore();    // +0x34 0x00673940
	virtual const tGLRgbQuad* mGetPalette();    // +0x38 0x006b2710
	virtual unsigned char mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries);    // +0x3c 0x006b2720
	virtual unsigned char mGetPaletteEntries(unsigned long start, unsigned long count, tGLRgbQuad* entries);    // +0x40 0x006b27c0

protected:
	tGDISurface(HBITMAP__* bitmap, const tGLPixFmt& format, unsigned int width, unsigned int height, long pitch, void* bits);    // 0x006b2520
	virtual ~tGDISurface();    // +0x00 0x006b26a0, the body is 0x006b26c0

	// tGDISurfMgr::mCreateSurface (0x006b2e40) builds one.
	friend class tGDISurfMgr;

public:
	int field_04;    // the reference count: the constructor sets 1
	tGLRectI field_08;    // 0, 0, width, height
	tGLPixFmt field_18;
	int field_54;    // the lock count (mLock, mUnlock)
	void* field_58;    // the pixels
	long field_5c;    // the pitch
	HBITMAP__* field_60;    // the destructor deletes it; mGetOSSpecificPtr returns it
	tGLRgbQuad* field_64;    // 256 colours for the palette format, owned
	HDC__* field_68;    // a memory device context, made for the palette format only
};

// The allocation 0x006b3119 (operator new of 0x6c bytes, then the constructor) gives the size.
typedef char tGDISurface_size_is_0x6c[ sizeof( tGDISurface ) == 0x6c ? 1 : -1 ];

#endif // tGDISurface_h
