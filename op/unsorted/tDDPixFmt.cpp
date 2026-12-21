#include <windows.h>
#include "unsorted/tDDSurface.h"

// FUNCTION: STARFLEETOP 0x006a6cb0
unsigned char tDDPixFmt::mSetFormat(const DDPIXELFORMAT& format)
{
    if ( format.dwFlags & DDPF_PALETTEINDEXED8 )
    {
        field_0034 = (ePixFmtID)1;
        field_0038 = 8;
        field_0004.mSetMask(0);
        field_0010.mSetMask(0);
        field_001c.mSetMask(0);
        field_0028.mSetMask(0);
        return 1;
    }
    if ( format.dwFlags & DDPF_RGB )
    {
        unsigned long bpp = format.dwRGBBitCount;
        unsigned long rMask = format.dwRBitMask;
        unsigned long gMask = format.dwGBitMask;
        unsigned long bMask = format.dwBBitMask;
        unsigned long aMask = (format.dwFlags & DDPF_ALPHAPIXELS) ? format.dwRGBAlphaBitMask : 0;
        field_0034 = mDeterminePixFmtID(bpp, rMask, gMask, bMask, aMask);
        if ( field_0034 != (ePixFmtID)0 )
        {
            field_0038 = bpp;
            field_0004.mSetMask(rMask);
            field_0010.mSetMask(gMask);
            field_001c.mSetMask(bMask);
            field_0028.mSetMask(aMask);
            return 1;
        }
    }
    field_0038 = 0;
    field_0004.mSetMask(0);
    field_0010.mSetMask(0);
    field_001c.mSetMask(0);
    field_0028.mSetMask(0);
    return 0;
}
