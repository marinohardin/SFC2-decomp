#include <windows.h>
#include "unsorted/tGLRgbQuad.h"
#include "unsorted/tDDSurface.h"

// FUNCTION: STARFLEETOP 0x006a6f40
unsigned char tDDSurface::mLock()
{
    if ( field_60 )
    {
        ++field_60;
        return 1;
    }
    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    int retry = 0;
    HRESULT result;
    do
    {
        result = field_58->Lock(0, (DDSURFACEDESC*)&desc, 0x801, 0);
        if ( result == DD_OK )
            break;
        if ( result != DDERR_SURFACELOST )
            break;
        if ( field_58->Restore() != DD_OK )
            return 0;
    } while ( ++retry < 2 );
    if ( result != DD_OK )
        return 0;
    ++field_60;
    field_64 = desc.lpSurface;
    field_68 = desc.lPitch;
    return 1;
}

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

// FUNCTION: STARFLEETOP 0x006a7090
unsigned char tDDSurface::mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries)
{
    if ( !field_70 || start + count > 256 )
        return 0;

    PALETTEENTRY colors[256];
    LPDIRECTDRAWPALETTE palette = 0;
    unsigned char usePalette = 0;
    unsigned char alpha = 0;
    if ( field_58->GetPalette(&palette) == DD_OK && palette && field_3c == 8 )
    {
        usePalette = 1;
        DWORD caps;
        if ( palette->GetCaps(&caps) == DD_OK && (caps & 0x400) )
            alpha = 1;
    }

    for ( unsigned long i = start; i < start + count; ++i, ++entries )
    {
        field_70[i] = *entries;
        colors[i].peRed = field_70[i].field_0x02;
        colors[i].peGreen = field_70[i].field_0x01;
        colors[i].peBlue = field_70[i].field_0x00;
        if ( alpha )
            colors[i].peFlags = field_70[i].field_0x03;
        else
            colors[i].peFlags = 0;
    }
    if ( usePalette )
    {
        palette->SetEntries(0, start, count, colors + start);
        palette->Release();
    }
    return 1;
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
