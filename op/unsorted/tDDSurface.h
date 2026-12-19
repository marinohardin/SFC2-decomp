#ifndef UNSORTED_TDDSURFACE_H
#define UNSORTED_TDDSURFACE_H

#include <ddraw.h>
#include "dmp3d/dx6/ddraw6.h"

class tGLPixFmt;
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

    char field_04[0x38];
    int field_3c;
    int field_40;
    unsigned char field_44;
    char field_45[0x13];
    LPDIRECTDRAWSURFACE field_58;
    char field_5c[4];
    int field_60;
    void* field_64;
    long field_68;
    char field_6c[4];
    tGLRgbQuad* field_70;
};

#endif
