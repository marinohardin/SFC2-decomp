#include <windows.h>
#include "unsorted/tGLRectI.h"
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
    HRESULT result;
    for ( int retry = 0; retry < 2; ++retry )
    {
        result = field_58->Lock(0, (DDSURFACEDESC*)&desc, 0x801, 0);
        if ( result == DD_OK )
            break;
        if ( result != DDERR_SURFACELOST )
            break;
        if ( field_58->Restore() != DD_OK )
            return 0;
    }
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
        for ( int retry = 0; retry < 2; ++retry )
        {
            result = field_58->Unlock(0);
            if ( result == DD_OK )
                break;
            if ( result != DDERR_SURFACELOST )
                break;
            if ( field_58->Restore() != DD_OK )
                return 0;
        }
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
    if ( field_58->GetPalette(&palette) == DD_OK && palette && field_04.field_0038 == 8 )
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
    for ( unsigned long i = start; i < end; ++i, ++entries )
        *entries = field_70[i];
    return 1;
}

// MATCH-ONLY: the original inlined tGLRectI::mWidth and mHeight (0x006a2220, 0x006a2240) here;
// tGLRectI.h only declares them.
static inline int RectWidth(const tGLRectI& rect)
{
    int width = rect.right - rect.left;
    return width < 0 ? 0 : width;
}

static inline int RectHeight(const tGLRectI& rect)
{
    int height = rect.bottom - rect.top;
    return height < 0 ? 0 : height;
}

// HYPOTHESIS: the emptiness test was an inline function too: written out in mFillRect, its
// return is merged with the end of the function instead of following the test.
static inline bool RectIsEmpty(const tGLRectI& rect)
{
    return rect.left >= rect.right || rect.top >= rect.bottom;
}

// FUNCTION: STARFLEETOP 0x006a7200
unsigned char tDDSurface::mFillRect(unsigned int color, const tGLRectI* rect)
{
    if ( field_58 )
    {
        tGLRectI r;
        if ( !rect )
        {
            r = mGetBounds();
        }
        else
        {
            const tGLRectI& bounds = mGetBounds();
            r.left = bounds.left < rect->left ? rect->left : bounds.left;
            r.top = bounds.top < rect->top ? rect->top : bounds.top;
            r.right = bounds.right > rect->right ? rect->right : bounds.right;
            r.bottom = bounds.bottom > rect->bottom ? rect->bottom : bounds.bottom;
        }
        if ( RectIsEmpty(r) )
            return 0;

        if ( RectWidth(r) * RectHeight(r) >= field_6c )
        {
            RECT ddRect;
            ddRect.left = r.left;
            ddRect.top = r.top;
            ddRect.right = r.right;
            ddRect.bottom = r.bottom;

            DDBLTFX fx;
            memset(&fx, 0, sizeof(fx));
            fx.dwSize = sizeof(fx);
            fx.dwFillColor = color;

            int locks = field_60;
            while ( field_60 > 0 )
                mUnlock();
            HRESULT result = field_58->Blt(&ddRect, 0, 0, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
            for ( int i = 0; i < locks; ++i )
                mLock();

            if ( result == DD_OK )
                return 1;
            if ( result == DDERR_SURFACELOST )
                mRestore();
        }
    }
    return tGLSurface::mFillRect(color, rect);
}

// FUNCTION: STARFLEETOP 0x006a7370
unsigned char tDDSurface::mCopyBits(const tGLRectI& rect, tGLSurface* source, int x, int y)
{
    LPDIRECTDRAWSURFACE sourceSurface = (LPDIRECTDRAWSURFACE)source->mGetOSSpecificPtr();
    if ( field_58 && sourceSurface )
    {
        tGLRectI r;
        const tGLRectI& bounds = mGetBounds();
        r.left = bounds.left < rect.left ? rect.left : bounds.left;
        r.top = bounds.top < rect.top ? rect.top : bounds.top;
        r.right = bounds.right > rect.right ? rect.right : bounds.right;
        r.bottom = bounds.bottom > rect.bottom ? rect.bottom : bounds.bottom;
        if ( RectIsEmpty(r) )
            return 0;

        RECT ddRect;
        ddRect.left = r.left;
        ddRect.top = r.top;
        ddRect.right = r.right;
        ddRect.bottom = r.bottom;

        int locks = field_60;
        int sourceLocks = source->mGetLockCnt();
        while ( field_60 > 0 )
            mUnlock();
        while ( source->mGetLockCnt() > 0 )
            source->mUnlock();

        RECT sourceRect;
        sourceRect.left = x;
        sourceRect.top = y;
        sourceRect.right = x + RectWidth(r);
        sourceRect.bottom = y + RectHeight(r);
        HRESULT result = field_58->Blt(&ddRect, sourceSurface, &sourceRect, DDBLT_WAIT, 0);
        if ( result == DDERR_SURFACELOST )
        {
            mRestore();
            source->mRestore();
        }

        int i;
        for ( i = 0; i < locks; ++i )
            mLock();
        for ( i = 0; i < sourceLocks; ++i )
            source->mLock();

        if ( result == DD_OK )
            return 1;
    }
    return tGLSurface::mCopyBits(rect, source, x, y);
}

// FUNCTION: STARFLEETOP 0x006a7530
unsigned char tDDSurface::mBltTrans(const tGLRectI& rect, tGLSurface* source, int x, int y, unsigned int key)
{
    LPDIRECTDRAWSURFACE sourceSurface = (LPDIRECTDRAWSURFACE)source->mGetOSSpecificPtr();
    if ( field_58 && sourceSurface )
    {
        tGLRectI r;
        const tGLRectI& bounds = mGetBounds();
        r.left = bounds.left < rect.left ? rect.left : bounds.left;
        r.top = bounds.top < rect.top ? rect.top : bounds.top;
        r.right = bounds.right > rect.right ? rect.right : bounds.right;
        r.bottom = bounds.bottom > rect.bottom ? rect.bottom : bounds.bottom;
        if ( RectIsEmpty(r) )
            return 0;

        RECT ddRect;
        ddRect.left = r.left;
        ddRect.top = r.top;
        ddRect.right = r.right;
        ddRect.bottom = r.bottom;

        int locks = field_60;
        int sourceLocks = source->mGetLockCnt();
        while ( field_60 > 0 )
            mUnlock();
        while ( source->mGetLockCnt() > 0 )
            source->mUnlock();

        RECT sourceRect;
        sourceRect.left = x;
        sourceRect.top = y;
        sourceRect.right = x + RectWidth(r);
        sourceRect.bottom = y + RectHeight(r);

        DDBLTFX fx;
        memset(&fx, 0, sizeof(fx));
        fx.dwSize = sizeof(fx);
        fx.ddckSrcColorkey.dwColorSpaceLowValue = key;
        fx.ddckSrcColorkey.dwColorSpaceHighValue = key;
        HRESULT result = field_58->Blt(&ddRect, sourceSurface, &sourceRect, DDBLT_KEYSRC | DDBLT_WAIT, &fx);
        if ( result == DDERR_SURFACELOST )
        {
            mRestore();
            source->mRestore();
        }

        int i;
        for ( i = 0; i < locks; ++i )
            mLock();
        for ( i = 0; i < sourceLocks; ++i )
            source->mLock();

        if ( result == DD_OK )
            return 1;
    }
    return tGLSurface::mBltTrans(rect, source, x, y, key);
}

static inline void setRect(long* r, long left, long top, long right, long bottom)
{
    r[0] = left;
    r[1] = top;
    r[2] = right;
    r[3] = bottom;
}

// FUNCTION: STARFLEETOP 0x006a7760
void tDDSurface::fn_006a7760(LPDIRECTDRAWSURFACE surface, DDSURFACEDESC2* desc, int a3)
{
    int locks = field_60;
    while ( field_60 > 0 )
        mUnlock();

    field_04.mSetFormat(desc->ddpfPixelFormat);
    field_44 = (desc->ddsCaps.dwCaps & DDSCAPS_VIDEOMEMORY) != 0;
    setRect(field_48, 0, 0, desc->dwWidth, desc->dwHeight);
    if ( field_58 && field_5c )
        field_58->Release();
    field_58 = surface;
    field_5c = (unsigned char)a3;
    field_64 = 0;
    field_68 = 0;
    field_6c = (int)(desc->dwHeight * desc->dwWidth) / 32;
    for ( int i = 0; i < locks; ++i )
        mLock();

    if ( field_04.field_0034 == 1 )
    {
        if ( !field_70 )
            field_70 = new tGLRgbQuad[256];
        if ( field_70 && surface )
        {
            LPDIRECTDRAWPALETTE palette = 0;
            if ( surface->GetPalette(&palette) == DD_OK && palette && field_04.field_0038 == 8 )
            {
                PALETTEENTRY colors[256];
                if ( palette->GetEntries(0, 0, 256, colors) == DD_OK )
                {
                    for ( int i = 0; i < 256; ++i )
                    {
                        field_70[i].field_0x02 = colors[i].peRed;
                        field_70[i].field_0x01 = colors[i].peGreen;
                        field_70[i].field_0x00 = colors[i].peBlue;
                        field_70[i].field_0x03 = 255;
                    }
                }
                palette->Release();
            }
        }
    }
    else if ( field_70 )
    {
        delete [] field_70;
        field_70 = 0;
    }
}

// FUNCTION: STARFLEETOP 0x006a78f0
int tDDSurface::mAddRef()
{
    return ++field_40;
}

namespace CryptoPP { class ECP; struct ECPPoint; template<class T> class ECPublicKey; }

// HYPOTHESIS: only the offset of the base point is known.
namespace CryptoPP { template<> class ECPublicKey<ECP>
{
public:
	const ECPPoint &BasePoint() const;

	char	field_00[0x48];
	char	field_48[1];
}; }

// FUNCTION: STARFLEETOP 0x006a7900
const CryptoPP::ECPPoint &CryptoPP::ECPublicKey<CryptoPP::ECP>::BasePoint() const
{
	return *(const ECPPoint *)field_48;
}

// FUNCTION: STARFLEETOP 0x006a7910
unsigned char tDDSurface::mIsVideoMemory()
{
    return field_44;
}
