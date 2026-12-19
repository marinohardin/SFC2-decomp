#ifndef UNSORTED_TDDSURFACE_H
#define UNSORTED_TDDSURFACE_H

#include <ddraw.h>
#include "dmp3d/dx6/ddraw6.h"

#include "unsorted/tGLPixFmt.h"

// The surface constructor at 0x006a6de0 builds tGLPixFmt at +4, then installs
// the vtable at 0x007b92f4. The SDK names its second slot (0x006a6cb0).
class tDDPixFmt : public tGLPixFmt
{
public:
    virtual unsigned char mSetFormat(const DDPIXELFORMAT& format);
};
struct tGLRectI;
struct tGLRgbQuad;

// The name is the RTTI's. HYPOTHESIS: a wrapper around one DirectDraw surface; 0x74 bytes
// (tDDSurfMgr::mInitBuffers allocates that much). Only the members its callers use are declared.
class tDDSurface
{
public:
    tDDSurface();
    // HYPOTHESIS: attaches the surface and its description.
    void fn_006a7760(LPDIRECTDRAWSURFACE surface, DDSURFACEDESC2* desc, int a3);

    // Slots 0 through 14 of 0x007b929c. Signatures from dmp3D_MSVCR.lib.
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

    tDDPixFmt field_04;
    int field_40;
    unsigned char field_44;
    char field_45[3];
    long field_48[4];    // bounds returned by 0x006a7900
    LPDIRECTDRAWSURFACE field_58;
    unsigned char field_5c;
    char field_5d[3];
    int field_60;
    void* field_64;
    long field_68;
    int field_6c;
    tGLRgbQuad* field_70;
};

#endif
