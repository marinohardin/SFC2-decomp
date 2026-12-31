// Unit:      unsorted/fn_006B32F0.cpp
// Functions: 0x006b32f0 to 0x006b37b0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tDDSurface.h"
#include "unsorted/tGDISurface.h"
#include "unsorted/tSysMemSurf.h"
#include "unsorted/tD3DViewSurfMgr.h"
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

// Also the slot of mIsCopyComplete: both hold this address.
// FUNCTION: STARFLEETOP 0x006b3bb0
unsigned char tDDSurfMgr::mIsSwapComplete()
{
    field_0004 = 0;
    return 1;
}
