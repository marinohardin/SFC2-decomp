#include <windows.h>
#include "unsorted/tGLRgbQuad.h"
#include "unsorted/tDDSurface.h"

// FUNCTION: STARFLEETOP 0x006a6fe0
unsigned char tDDSurface::mUnlock()
{
    if ( field_60 <= 0 )
        return 0;
    if ( --field_60 == 0 )
    {
        HRESULT result;
        int retry = 0;
        do
        {
            result = field_58->Unlock(0);
            if ( result == DD_OK )
                return 1;
            if ( result != DDERR_SURFACELOST )
                break;
            if ( field_58->Restore() != DD_OK )
                return 0;
            if ( ++retry >= 2 )
                return 0;
        } while ( true );
        if ( result != DD_OK )
            return 0;
    }
    return 1;
}

// FUNCTION: STARFLEETOP 0x006a7040
unsigned char tDDSurface::mIsLost()
{
    if ( !field_58 )
        return 1;
    return field_58->IsLost() != DD_OK;
}

// FUNCTION: STARFLEETOP 0x006a7060
unsigned char tDDSurface::mRestore()
{
    if ( !field_58 )
        return 1;
    return field_58->Restore() == DD_OK;
}

// FUNCTION: STARFLEETOP 0x006a7080
const tGLRgbQuad* tDDSurface::mGetPalette()
{
    return field_70;
}

// FUNCTION: STARFLEETOP 0x006a71b0
unsigned char tDDSurface::mGetPaletteEntries(unsigned long start, unsigned long count, tGLRgbQuad* entries)
{
    if ( !field_70 || start + count > 256 )
        return 0;
    unsigned long end = start + count;
    while ( start < end )
        *entries++ = field_70[start++];
    return 1;
}

// FUNCTION: STARFLEETOP 0x006a78f0
int tDDSurface::mAddRef()
{
    return ++field_40;
}

// FUNCTION: STARFLEETOP 0x006a7910
unsigned char tDDSurface::mIsVideoMemory()
{
    return field_44;
}
