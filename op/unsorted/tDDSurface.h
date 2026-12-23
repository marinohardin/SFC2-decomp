#ifndef UNSORTED_TDDSURFACE_H
#define UNSORTED_TDDSURFACE_H

#include <ddraw.h>
#include "dmp3d/dx6/ddraw6.h"

#include "unsorted/tGLPixFmt.h"

class tGLSurface;
struct tGLRectI;
struct tGLRgbQuad;

// The surface constructor at 0x006a6de0 builds tGLPixFmt at +4, then installs
// the vtable at 0x007b92f4. The SDK names its second slot (0x006a6cb0).
class tDDPixFmt : public tGLPixFmt
{
public:
    virtual unsigned char mSetFormat(const DDPIXELFORMAT& format);
};

// The name is the RTTI's. HYPOTHESIS: a wrapper around one DirectDraw surface; 0x74 bytes
// (tDDSurfMgr::mInitBuffers allocates that much). The constructor (0x006a6de0) and destructor
// (0x006a6eb0) store tGLSurface's vtable 0x007b91c0, so the class derives from it. The base is not
// declared here because no header has tGLSurface yet.
class tDDSurface
{
public:
    tDDSurface();
    // HYPOTHESIS: attaches the surface and its description.
    void fn_006a7760(LPDIRECTDRAWSURFACE surface, DDSURFACEDESC2* desc, int a3);

    // Slots 0 through 20 of 0x007b929c. Signatures from dmp3D_MSVCR.lib. Slot 17 is tGLSurface's own
    // mRGBToNative and only holds its place until the base is declared. The last three call
    // tGLSurface's own as a fallback.
    virtual ~tDDSurface();
    virtual int mAddRef();
    virtual int mRelease();
    virtual const tGLPixFmt& mGetPixFmt();
    virtual const tGLRectI& mGetBounds();
    virtual unsigned char mIsVideoMemory();
    virtual void* mGetOSSpecificPtr();
    virtual unsigned char mLock();
    virtual unsigned char mUnlock();
    virtual int mGetLockCnt();
    virtual long mGetPitch();
    virtual void* mGetBitsPtr();
    virtual unsigned char mIsLost();
    virtual unsigned char mRestore();
    virtual const tGLRgbQuad* mGetPalette();
    virtual unsigned char mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries);
    virtual unsigned char mGetPaletteEntries(unsigned long start, unsigned long count, tGLRgbQuad* entries);
    virtual unsigned long mRGBToNative(const tGLRgbQuad& color);    // +0x44 0x006a12a0
    virtual unsigned char mFillRect(unsigned int color, const tGLRectI* rect);    // +0x48 0x006a7200
    virtual unsigned char mCopyBits(const tGLRectI& rect, tGLSurface* source, int x, int y);    // +0x4c 0x006a7370
    virtual unsigned char mBltTrans(const tGLRectI& rect, tGLSurface* source, int x, int y, unsigned int key);    // +0x50 0x006a7530

    tDDPixFmt field_04;
    int field_40;    // the reference count (mAddRef, mRelease)
    unsigned char field_44;
    char field_45[3];
    long field_48[4];    // a tGLRectI, the bounds returned by 0x006a7900
    LPDIRECTDRAWSURFACE field_58;
    unsigned char field_5c;    // set when field_58 is released with this object
    char field_5d[3];
    int field_60;    // the lock count
    void* field_64;    // the pixels, which mGetBitsPtr returns while locked
    long field_68;    // the pitch, which mGetPitch returns while locked
    int field_6c;    // the area below which mFillRect uses tGLSurface's
    tGLRgbQuad* field_70;    // the palette, owned
};

typedef char tDDSurface_size_is_0x74[ sizeof( tDDSurface ) == 0x74 ? 1 : -1 ];
typedef char tDDSurface_field_48_is_0x48[ (int)&((tDDSurface *)0)->field_48 == 0x48 ? 1 : -1 ];

#endif
