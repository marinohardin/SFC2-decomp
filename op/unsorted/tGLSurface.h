//	tGLSurface.h: tGLSurface, the abstract base of the drawing surfaces (tSysMemSurf, tBmpSurf,
//	tDDSurface, tGDISurface), and the pixel format converters its mCopyBits calls.
#ifndef tGLSurface_h
#define tGLSurface_h 1

class tGLPixFmt;
struct tGLRectI;
struct tGLRgbQuad;

// Slot order from the vtable 0x007b91c0: 21 slots, 1 to 16 pure (0x00737f86). The names and
// signatures of the pure slots are tDDSurface's (tDDSurface.h), which overrides them. The only
// member is the vtable pointer: tSysMemSurf's constructor (0x006a2a00) stores its own first
// field at +0x4.
class tGLSurface
{
public:
	virtual ~tGLSurface();    // slot 0; 0x006a2a70, deleting destructor 0x006a2a80
	void* scalar_deleting_destructor(unsigned char flags);
	virtual int mAddRef() = 0;
	virtual int mRelease() = 0;
	virtual const tGLPixFmt& mGetPixFmt() = 0;
	virtual const tGLRectI& mGetBounds() = 0;
	virtual unsigned char mIsVideoMemory() = 0;
	virtual void* mGetOSSpecificPtr() = 0;
	virtual unsigned char mLock() = 0;
	virtual unsigned char mUnlock() = 0;
	virtual int mGetLockCnt() = 0;
	virtual long mGetPitch() = 0;
	virtual void* mGetBitsPtr() = 0;
	virtual unsigned char mIsLost() = 0;
	virtual unsigned char mRestore() = 0;
	virtual const tGLRgbQuad* mGetPalette() = 0;
	virtual unsigned char mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries) = 0;
	virtual unsigned char mGetPaletteEntries(unsigned long start, unsigned long count, tGLRgbQuad* entries) = 0;
	// The nearest palette index, or the colour packed for the pixel format.
	virtual unsigned long mRGBToNative(const tGLRgbQuad& color);    // slot 17, 0x006a12a0
	// A null rectangle fills the whole surface.
	virtual unsigned char mFillRect(unsigned int color, const tGLRectI* rect);    // slot 18, 0x006a13c0
	// HYPOTHESIS: the signature: the body clips the first argument to the bounds and calls the
	// second's slots; the last two are the source's x and y.
	virtual unsigned char mCopyBits(const tGLRectI& rect, tGLSurface* source, int x, int y);    // slot 19, 0x006a1770
	// As mCopyBits, but skips the pixels equal to the last argument.
	virtual unsigned char mBltTrans(const tGLRectI& rect, tGLSurface* source, int x, int y, unsigned int transparent);    // slot 20, 0x006a2620
};

typedef char tGLSurface_size_is_0x4[ sizeof( tGLSurface ) == 0x4 ? 1 : -1 ];

// Inline in the original: tSysMemSurf's destructor (0x006a2c90) and the deleting destructor
// (0x006a2a80) store this class's vtable without calling 0x006a2a70.
inline tGLSurface::~tGLSurface()
{
}

// The converters mCopyBits (0x006a1770) picks by the two pixel format ids. It passes each the
// clipped rectangle, itself, the source surface and the source's x and y.
void PAL8_To_RGB565(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y);    // 0x006a1cd0
void PAL8_To_ARGB1555(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y);    // 0x006a1e40
void RGB565_To_RGB888(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y);    // 0x006a20f0
void RGB888_To_RGB555(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y);    // 0x006a2260
void RGB888_To_RGB565(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y);    // 0x006a23a0
void RGB888_To_ARGB1555(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y);    // 0x006a24e0

#endif // tGLSurface_h
