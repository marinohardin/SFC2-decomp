// Unit:      unsorted/fn_006B32F0.cpp
// Functions: 0x006b32f0 to 0x006b37b0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tDDSurface.h"
#include "unsorted/tGDISurface.h"
#include "unsorted/tSysMemSurf.h"
#include "unsorted/tD3DViewSurfMgr.h"
#include "unsorted/tGLRectI.h"
#include "Tiger/tSndMemMgr.h"
#include "dmp3d/glsurface/tDDSurfMgr.h"

// HYPOTHESIS: the slot name follows the field read, the lock count.
// FUNCTION: STARFLEETOP 0x006b32f0
int tDDSurface::mGetLockCnt()
{
    return field_60;
}

// FUNCTION: STARFLEETOP 0x006b3300
unsigned char tGDISurface::mLock()
{
    ++field_0054;
    return 1;
}

// FUNCTION: STARFLEETOP 0x006b3320
long tSysMemSurf::mGetPitch()
{
    if (field_54 > 0)
        return field_5c;
    return 0;
}

// FUNCTION: STARFLEETOP 0x006b3330
void* tSysMemSurf::mGetBitsPtr()
{
    if (field_54 > 0)
        return field_58;
    return 0;
}

// FUNCTION: STARFLEETOP 0x006b3340
unsigned char tD3DViewSurfMgr::mInitFullScreenFlipping(unsigned int, unsigned int, unsigned int, void *, void *, unsigned int)
{
    field_0004 = 6;
    return 0;
}

// FUNCTION: STARFLEETOP 0x006b3350
long tListMemberWithHandle::vfunc_1c()
{
    return field_0c;
}

// The caller's display mode callback (0x00c7c60c).
extern unsigned char (*g_00c7c60c)( int, int, int, void * );

// FUNCTION: STARFLEETOP 0x006b3570
HRESULT WINAPI tDDSurfMgr::mEnumDisplayModesCallback( DDSURFACEDESC2 *desc, LPVOID context )
{
    if ( ( desc->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8 )
        || ( ( desc->ddpfPixelFormat.dwFlags & DDPF_RGB ) && desc->ddpfPixelFormat.dwRGBBitCount >= 8 ) )
    {
        if ( !g_00c7c60c( desc->dwWidth, desc->dwHeight, desc->ddpfPixelFormat.dwRGBBitCount, context ) )
            return DDENUMRET_CANCEL;
    }

    return DDENUMRET_OK;
}

// MATCH-ONLY: the original compiled the three functions with error reports below in its own
// tDDSurfMgr.cpp; the #line pairs give __FILE__ and __LINE__ that file's values.

// FUNCTION: STARFLEETOP 0x006b35c0
unsigned char tDDSurfMgr::mEnumDispModes( unsigned char (*callback)( int, int, int, void * ), void *context )
{
    LPDIRECTDRAW dd = fDD;
    LPDIRECTDRAW2 dd2 = fDD2;
    int created = 0;

    if ( !dd2 )
    {
        created = 1;
        HRESULT hr = DirectDrawCreate( NULL, &dd, NULL );
        if ( hr != DD_OK )
        {
#line 164 "tDDSurfMgr.cpp"
            mDDCheck( hr, __FILE__, __LINE__, "tDDSurfMgr::mEnumDispModes(): DirectDrawCreate() failed" );
#line 92 "fn_006B32F0.cpp"
            return false;
        }

        hr = dd->QueryInterface( IID_IDirectDraw2, (void **)&dd2 );
        if ( hr != DD_OK )
        {
#line 175 "tDDSurfMgr.cpp"
            mDDCheck( hr, __FILE__, __LINE__, "tDDSurfMgr::mEnumDispModes(): Could not obtain DirectDraw2 interface" );
#line 101 "fn_006B32F0.cpp"
            dd->Release();
            return false;
        }
    }

    g_00c7c60c = callback;
    HRESULT hr = dd2->EnumDisplayModes( 0, NULL, context, (LPDDENUMMODESCALLBACK)mEnumDisplayModesCallback );
#line 189 "tDDSurfMgr.cpp"
    mDDCheck( hr, __FILE__, __LINE__, "tDDSurfMgr::mEnumDispModes(): IDirectDraw2::EnumDisplayModes() failed" );
#line 111 "fn_006B32F0.cpp"

    if ( created )
    {
        if ( dd )
            dd->Release();
        if ( dd2 )
            dd2->Release();
    }

    return hr == DD_OK;
}

// HYPOTHESIS: only the callee's symbol differs: the exe knows 0x006b4090 as tDDSurfMgr::mInit, and
// the tree claims it as fn_006b4090. The same holds for the two functions below.
// FUNCTION: STARFLEETOP 0x006b36d0
unsigned char tDDSurfMgr::mInitFullScreenFlipping( unsigned int bitDepth, unsigned int width, unsigned int height, void *pWnd, void *arg5, unsigned int arg6 )
{
    return fn_006b4090( bitDepth, width, height, width, height, true, true, arg6, (HWND)pWnd, (int)arg5 );
}

// HYPOTHESIS: as above, the callee's symbol.
// FUNCTION: STARFLEETOP 0x006b3700
unsigned char tDDSurfMgr::mInitFullScreenBitBlt( unsigned int bitDepth, unsigned int width, unsigned int height, unsigned int backWidth, unsigned int backHeight, void *pWnd, void *arg7 )
{
    return fn_006b4090( bitDepth, backWidth, backHeight, width, height, true, false, 1, (HWND)pWnd, (int)arg7 );
}

// HYPOTHESIS: as above, the callee's symbol.
// FUNCTION: STARFLEETOP 0x006b3740
unsigned char tDDSurfMgr::mInitWindowed( unsigned int bitDepth, unsigned int width, unsigned int height, void *pWnd, void *arg5 )
{
    HWND desktop = GetDesktopWindow();
    HDC hdc = GetDC( desktop );
    int screenWidth = GetDeviceCaps( hdc, HORZRES );
    int screenHeight = GetDeviceCaps( hdc, VERTRES );
    ReleaseDC( desktop, hdc );

    return fn_006b4090( bitDepth, width, height, screenWidth, screenHeight, false, false, 1, (HWND)pWnd, (int)arg5 );
}

// FUNCTION: STARFLEETOP 0x006b38c0
unsigned char tDDSurfMgr::mSwapBuffers( unsigned char wait )
{
    if ( m75c )
        return false;

    LPDIRECTDRAWSURFACE front = fDDFront;
    LPDIRECTDRAWSURFACE back = m72c;
    if ( !front )
    {
        field_0004 = 3;
        return false;
    }
    if ( !back )
    {
        field_0004 = 3;
        return false;
    }

    if ( fFlag3 )
    {
        HRESULT hr;
        for ( int i = 0; i < 2; i++ )
        {
            hr = front->Flip( back, DDFLIP_WAIT );
            if ( hr == DD_OK )
                break;
            if ( hr != DDERR_SURFACELOST )
                break;
            if ( front->IsLost() )
                front->Restore();
            if ( back->IsLost() )
                back->Restore();
        }
        if ( hr != DD_OK )
        {
#line 401 "tDDSurfMgr.cpp"
            mDDCheck( hr, __FILE__, __LINE__, "tDDSurfMgr::mSwapBuffers(): DirectDraw flip failure" );
#line 190"fn_006B32F0.cpp"
            field_0004 = 2;
            return false;
        }
        field_0004 = 0;
        return true;
    }

    tGLRectI destRect;
    destRect.left = 0;
    destRect.top = 0;
    destRect.right = m748.right - m748.left;
    destRect.bottom = m748.bottom - m748.top;

    tGLRectI sourceRect;
    sourceRect.left = 0;
    sourceRect.top = 0;
    sourceRect.right = m724;
    sourceRect.bottom = m728;

    return mCopyToFront( destRect, sourceRect, m6a4, wait );
}

// FUNCTION: STARFLEETOP 0x006b3a30
unsigned char tDDSurfMgr::mCopyToFront( const tGLRectI &destRect, const tGLRectI &sourceRect, tGLSurface *surface, unsigned char )
{
    if ( m75c )
        return false;

    LPDIRECTDRAWSURFACE front = fDDFront;
    if ( !front )
    {
        field_0004 = 3;
        return false;
    }

    if ( !surface )
    {
        surface = m6a4;
        if ( !surface )
        {
            field_0004 = 3;
            return false;
        }
    }

    LPDIRECTDRAWSURFACE source = (LPDIRECTDRAWSURFACE)surface->mGetOSSpecificPtr();
    if ( !source )
    {
        field_0004 = 13;
        return false;
    }

    RECT dest;
    dest.left = destRect.left;
    dest.top = destRect.top;
    dest.right = destRect.right;
    dest.bottom = destRect.bottom;
    OffsetRect( &dest, m748.left, m748.top );

    RECT src;
    src.left = sourceRect.left;
    src.top = sourceRect.top;
    src.right = sourceRect.right;
    src.bottom = sourceRect.bottom;

    HRESULT hr;
    for ( int i = 0; i < 2; i++ )
    {
        hr = front->Blt( &dest, source, &src, DDBLT_WAIT, NULL );
        if ( hr == DD_OK )
            break;
        if ( hr != DDERR_SURFACELOST )
            break;
        if ( front->IsLost() )
            front->Restore();
        if ( source->IsLost() )
            source->Restore();
    }
    if ( hr != DD_OK )
    {
#line 535 "tDDSurfMgr.cpp"
        mDDCheck( hr, __FILE__, __LINE__, "tDDSurfMgr::mCopyToFront(): DirectDraw BitBlt() failure" );
#line 273"fn_006B32F0.cpp"
        field_0004 = 2;
        return false;
    }

    field_0004 = 0;
    return true;
}

// Also the slot of mIsCopyComplete: both hold this address.
// FUNCTION: STARFLEETOP 0x006b3bb0
unsigned char tDDSurfMgr::mIsSwapComplete()
{
    field_0004 = 0;
    return 1;
}

#include "unsorted/tGLPixFmt_accessors.h"

// FUNCTION: STARFLEETOP 0x006b3bc0
tGLSurface *tDDSurfMgr::mCreateSurface( const tGLPixFmt &pixFmt, unsigned int width, unsigned int height, unsigned char videoMemory )
{
    if ( !videoMemory )
        return ( (tGLSurfMgr *)this )->tGLSurfMgr::mCreateSurface( pixFmt, width, height, 0 );

    if ( width == 0 )
    {
        field_0004 = 8;
        return NULL;
    }
    if ( height == 0 )
    {
        field_0004 = 9;
        return NULL;
    }
    if ( !PixFmtIsValid( pixFmt ) )
    {
        field_0004 = 7;
        return NULL;
    }

    // Video memory first, then system memory.
    for ( int i = 0; i < 2; i++ )
    {
        LPDIRECTDRAWSURFACE surface;
        DDSURFACEDESC2 ddsd;
        memset( &ddsd, 0, sizeof( ddsd ) );
        ddsd.dwSize = sizeof( ddsd );
        ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
        ddsd.dwWidth = width;
        ddsd.dwHeight = height;
        ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | ( i == 0 ? DDSCAPS_VIDEOMEMORY : DDSCAPS_SYSTEMMEMORY );
        ddsd.ddpfPixelFormat.dwSize = sizeof( ddsd.ddpfPixelFormat );
        if ( PixFmtID( pixFmt ) == 1 )
        {
            ddsd.ddpfPixelFormat.dwFlags = DDPF_PALETTEINDEXED8;
        }
        else
        {
            ddsd.ddpfPixelFormat.dwFlags = DDPF_RGB;
            ddsd.ddpfPixelFormat.dwRBitMask = PixFmtMask( pixFmt, 0 );
            ddsd.ddpfPixelFormat.dwGBitMask = PixFmtMask( pixFmt, 1 );
            ddsd.ddpfPixelFormat.dwBBitMask = PixFmtMask( pixFmt, 2 );
            ddsd.ddpfPixelFormat.dwRGBAlphaBitMask = PixFmtMask( pixFmt, 3 );
        }
        ddsd.ddpfPixelFormat.dwRGBBitCount = PixFmtBits( pixFmt );

        HRESULT hr = fDD2->CreateSurface( (LPDDSURFACEDESC)&ddsd, &surface, NULL );
        if ( hr != DD_OK )
        {
#line 627 "tDDSurfMgr.cpp"
            mDDCheck( hr, __FILE__, __LINE__, "tDDSurfMgr::mCreateSurface(): Could not create surface" );
#line 345 "fn_006B32F0.cpp"
            continue;
        }

        memset( &ddsd, 0, sizeof( ddsd ) );
        ddsd.dwSize = sizeof( ddsd );
        hr = surface->GetSurfaceDesc( (LPDDSURFACEDESC)&ddsd );
        if ( hr != DD_OK )
        {
#line 638 "tDDSurfMgr.cpp"
            mDDCheck( hr, __FILE__, __LINE__, "tDDSurfMgr::mCreateSurface(): Could not obtain surface description" );
#line 356 "fn_006B32F0.cpp"
            surface->Release();
            field_0004 = 7;
            break;
        }

        tDDSurface *result = new tDDSurface;
        if ( !result )
        {
            field_0004 = 4;
            surface->Release();
            break;
        }
        result->fn_006a7760( surface, &ddsd, 1 );
        return result;
    }

    field_0004 = 7;
    return NULL;
}
