#define STRICT
#include <windows.h>
#include "dmp3d/dx6/d3dframe.h"

// FUNCTION: STARFLEETOP 0x006a7c20
CD3DFramework::CD3DFramework()
{
    m_hWnd             = NULL;
    m_bIsFullscreen    = FALSE;
    m_dwRenderWidth    = 0L;
    m_dwRenderHeight   = 0L;
    m_pddsFrontBuffer  = NULL;
    m_pddsBackBuffer   = NULL;
    m_pddsRenderTarget = NULL;
    m_pddsZBuffer      = NULL;
    m_pd3dDevice       = NULL;
    m_pvViewport       = NULL;
    m_pDD              = NULL;
    m_pD3D             = NULL;
    m_dwDeviceMemType  = NULL;
}

// FUNCTION: STARFLEETOP 0x006a7c50
CD3DFramework::~CD3DFramework()
{
    DestroyObjects();
}

// FUNCTION: STARFLEETOP 0x006a7c60
HRESULT CD3DFramework::DestroyObjects()
{
    LONG nDD  = 0L;
    LONG nD3D = 0L;

    SAFE_RELEASE( m_pvViewport );

    if( m_pd3dDevice )
        nD3D = m_pd3dDevice->Release();
    m_pd3dDevice = NULL;

    // In windowed mode, release the explicitly created backbuffer.
    if( FALSE == m_bIsFullscreen )
        SAFE_RELEASE( m_pddsBackBuffer );
    SAFE_RELEASE( m_pddsRenderTarget );
    SAFE_RELEASE( m_pddsZBuffer );
    SAFE_RELEASE( m_pddsFrontBuffer );
    SAFE_RELEASE( m_pD3D );

    if( m_pDD )
    {
        m_pDD->SetCooperativeLevel( m_hWnd, DDSCL_NORMAL );
        nDD = m_pDD->Release();
    }
    m_pDD = NULL;

    // Both reference counts must reach zero.
    if( nDD || nD3D )
        return D3DFWERR_NONZEROREFCOUNT;

    return S_OK;
}

// FUNCTION: STARFLEETOP 0x006a7d20
HRESULT CD3DFramework::Initialize( HWND hWnd, GUID* pDriverGUID, GUID* pDeviceGUID,
                                   DDSURFACEDESC2* pMode, DWORD dwFlags )
{
    HRESULT hr;

    // Check params. A NULL mode is valid for windowed modes only.
    if( ( NULL==hWnd ) || ( NULL==pMode && (dwFlags&D3DFW_FULLSCREEN) ) )
        return E_INVALIDARG;

    // Setup state for windowed/fullscreen mode
    m_hWnd          = hWnd;
    m_bIsFullscreen = ( dwFlags & D3DFW_FULLSCREEN ) ? TRUE : FALSE;

    // Create the D3D objects
    if( FAILED( hr = CreateEnvironment( pDriverGUID, pDeviceGUID, pMode, dwFlags ) ) )
    {
        DestroyObjects();
        if( E_FAIL == hr )
            hr = D3DFWERR_INITIALIZATIONFAILED;
    }

    return hr;
}

// FUNCTION: STARFLEETOP 0x006a7d90
HRESULT CD3DFramework::CreateEnvironment( GUID* pDriverGUID, GUID* pDeviceGUID,
                                          DDSURFACEDESC2* pMode, DWORD dwFlags )
{
    HRESULT hr;

    // Create the DDraw object
    if( FAILED( hr = CreateDirectDraw( pDriverGUID, dwFlags ) ) )
        return hr;

    // Create the Direct3D object
    if( pDeviceGUID )
        if( FAILED( hr = CreateDirect3D( pDeviceGUID, dwFlags ) ) )
            return hr;

    // Create the front and back buffers, and attach a clipper
    if( FAILED( hr = CreateBuffers( pMode, dwFlags ) ) )
        return hr;

    // Without a device GUID the app wants 2D only
    if( pDeviceGUID )
    {
        // Create and attach the zbuffer
        if( dwFlags & D3DFW_ZBUFFER )
            if( FAILED( hr = CreateZBuffer() ) )
                return hr;

        // A palettized display mode is not supported
        DDSURFACEDESC2 ddsd;
        ddsd.dwSize = sizeof(DDSURFACEDESC2);
        m_pDD->GetDisplayMode( &ddsd );
        if( ddsd.ddpfPixelFormat.dwRGBBitCount <= 8 )
            return D3DFWERR_INVALIDMODE;

        // Create the 3D device
        if( FAILED( m_pD3D->CreateDevice( *pDeviceGUID, m_pddsRenderTarget,
                                          &m_pd3dDevice, NULL ) ) )
            return D3DFWERR_NO3DDEVICE;

        // Create the viewport and attach it to the device
        D3DVIEWPORT2 vp;
        D3DUtil_InitViewport( vp, m_dwRenderWidth, m_dwRenderHeight );

        if( FAILED( m_pD3D->CreateViewport( &m_pvViewport, NULL ) ) ||
            FAILED( m_pd3dDevice->AddViewport( m_pvViewport ) ) ||
            FAILED( m_pvViewport->SetViewport2( &vp ) ) ||
            FAILED( m_pd3dDevice->SetCurrentViewport( m_pvViewport ) ) )
            return D3DFWERR_NOVIEWPORT;
    }

    return S_OK;
}

// FUNCTION: STARFLEETOP 0x006a7ee0
HRESULT CD3DFramework::CreateDirectDraw( GUID* pDriverGUID, DWORD dwFlags )
{
    // Create the DirectDraw interface, and query for the DD4 interface
    LPDIRECTDRAW pDD;
    if( FAILED( DirectDrawCreate( pDriverGUID, &pDD, NULL ) ) )
        return D3DFWERR_NODIRECTDRAW;

    if( FAILED( pDD->QueryInterface( IID_IDirectDraw4, (VOID**)&m_pDD ) ) )
    {
        pDD->Release();
        return D3DFWERR_NODIRECTDRAW;
    }
    pDD->Release();

    // Set the Windows cooperative level
    DWORD dwCoopFlags = DDSCL_NORMAL;
    if( m_bIsFullscreen )
        dwCoopFlags = DDSCL_ALLOWREBOOT|DDSCL_EXCLUSIVE|DDSCL_FULLSCREEN;

    // HYPOTHESIS: 0x20 and 0x10 are framework flags added for this game (no name in the exe or
    // the SDK); 0x20 keeps the window untouched, and unless 0x10 is set the cooperative level
    // gets 0x800, which takes the place of the sample's DDSCL_FPUSETUP.
    if( dwFlags & 0x00000020 )
        dwCoopFlags |= DDSCL_NOWINDOWCHANGES;

    if( 0L == ( dwFlags & 0x00000010 ) )
        dwCoopFlags |= 0x00000800L;

    if( FAILED( m_pDD->SetCooperativeLevel( m_hWnd, dwCoopFlags ) ) )
        return D3DFWERR_COULDNTSETCOOPLEVEL;

    return S_OK;
}

// FUNCTION: STARFLEETOP 0x006a7f80
HRESULT CD3DFramework::CreateDirect3D( GUID* pDeviceGUID, DWORD dwFlags )
{
    // Query DirectDraw for access to Direct3D
    if( FAILED( m_pDD->QueryInterface( IID_IDirect3D3, (VOID**)&m_pD3D ) ) )
        return D3DFWERR_NODIRECT3D;

    // Use the FindDevice call to get the device description
    D3DFINDDEVICESEARCH search;
    D3DFINDDEVICERESULT result;
    ZeroMemory( &result, sizeof(D3DFINDDEVICERESULT) );
    ZeroMemory( &search, sizeof(D3DFINDDEVICESEARCH) );
    result.dwSize  = sizeof(D3DFINDDEVICERESULT);
    search.dwSize  = sizeof(D3DFINDDEVICESEARCH);
    search.dwFlags = D3DFDS_GUID;
    search.guid    = *pDeviceGUID;

    if( FAILED( m_pD3D->FindDevice( &search, &result ) ) )
        return D3DFWERR_NODIRECT3D;

    // Keep the device description, and note where the device's surfaces must live
    if( 0L == result.ddHwDesc.dwFlags )
    {
        m_dwDeviceMemType = DDSCAPS_SYSTEMMEMORY;
        memcpy( &m_ddDeviceDesc, &result.ddSwDesc, sizeof(D3DDEVICEDESC) );
    }
    else
    {
        m_dwDeviceMemType = DDSCAPS_VIDEOMEMORY;
        memcpy( &m_ddDeviceDesc, &result.ddHwDesc, sizeof(D3DDEVICEDESC) );
    }

    // Find a zbuffer pixel format for the device, with a stencil buffer if one is wanted
    ZeroMemory( &m_ddpfZBuffer, sizeof(DDPIXELFORMAT) );
    if( dwFlags & D3DFW_STENCILBUFFER )
        m_ddpfZBuffer.dwFlags = DDPF_ZBUFFER|DDPF_STENCILBUFFER;
    else
        m_ddpfZBuffer.dwFlags = DDPF_ZBUFFER;

    m_pD3D->EnumZBufferFormats( *pDeviceGUID, EnumZBufferFormatsCallback,
                                (VOID*)&m_ddpfZBuffer );

    if( sizeof(DDPIXELFORMAT) != m_ddpfZBuffer.dwSize )
        return D3DFWERR_NOZBUFFER;

    return S_OK;
}

// FUNCTION: STARFLEETOP 0x006a80d0
HRESULT WINAPI EnumZBufferFormatsCallback( DDPIXELFORMAT* pddpf, VOID* pddpfDesired )
{
    if( NULL == pddpf || NULL == pddpfDesired )
        return D3DENUMRET_CANCEL;

    if( pddpf->dwFlags == ((DDPIXELFORMAT*)pddpfDesired)->dwFlags )
    {
        memcpy( pddpfDesired, pddpf, sizeof(DDPIXELFORMAT) );

        if( pddpf->dwZBufferBitDepth == 16 )
            return D3DENUMRET_CANCEL;
    }

    return D3DENUMRET_OK;
}

// FUNCTION: STARFLEETOP 0x006a8110
HRESULT CD3DFramework::CreateBuffers( DDSURFACEDESC2* pddsd, DWORD dwFlags )
{
    HRESULT hr;
    DDSURFACEDESC2 ddsd;

    if( dwFlags & D3DFW_FULLSCREEN )
    {
        // The render target covers the whole screen
        SetRect( &m_rcViewportRect, 0, 0, pddsd->dwWidth, pddsd->dwHeight );
        m_rcScreenRect   = m_rcViewportRect;
        m_dwRenderWidth  = m_rcViewportRect.right;
        m_dwRenderHeight = m_rcViewportRect.bottom;

        // 320x200x8 is the standard VGA mode 13h
        DWORD dwModeFlags = 0;
        if( 320 == m_dwRenderWidth && 200 == m_dwRenderHeight &&
            8 == pddsd->ddpfPixelFormat.dwRGBBitCount )
            dwModeFlags = DDSDM_STANDARDVGAMODE;

        // Set the display mode
        if( FAILED( m_pDD->SetDisplayMode( m_dwRenderWidth, m_dwRenderHeight,
                                           pddsd->ddpfPixelFormat.dwRGBBitCount,
                                           pddsd->dwRefreshRate, dwModeFlags ) ) )
            return D3DFWERR_BADDISPLAYMODE;

        // Setup to create the primary surface, with a backbuffer if one is wanted
        D3DUtil_InitSurfaceDesc( ddsd, DDSD_CAPS );
        ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE|DDSCAPS_3DDEVICE;
        if( dwFlags & D3DFW_BACKBUFFER )
        {
            ddsd.dwFlags          |= DDSD_BACKBUFFERCOUNT;
            ddsd.ddsCaps.dwCaps    = DDSCAPS_PRIMARYSURFACE|DDSCAPS_3DDEVICE|
                                     DDSCAPS_FLIP|DDSCAPS_COMPLEX;
            ddsd.dwBackBufferCount = 1;
        }

        // Create the primary surface
        if( FAILED( hr = m_pDD->CreateSurface( &ddsd, &m_pddsFrontBuffer, NULL ) ) )
        {
            if( hr != DDERR_OUTOFVIDEOMEMORY )
                return D3DFWERR_NOPRIMARY;
            return hr;
        }

        // Get the backbuffer, which was created along with the primary
        if( dwFlags & D3DFW_BACKBUFFER )
        {
            DDSCAPS2 ddscaps;
            ddscaps.dwCaps = DDSCAPS_BACKBUFFER;
            if( FAILED( hr = m_pddsFrontBuffer->GetAttachedSurface( &ddscaps,
                                                                    &m_pddsBackBuffer ) ) )
            {
                if( hr != DDERR_OUTOFVIDEOMEMORY )
                    return D3DFWERR_NOBACKBUFFER;
                return hr;
            }
        }
    }
    else
    {
        // Get the dimensions of the viewport and screen bounds
        GetClientRect( m_hWnd, &m_rcViewportRect );
        GetClientRect( m_hWnd, &m_rcScreenRect );
        ClientToScreen( m_hWnd, (POINT*)&m_rcScreenRect.left );
        ClientToScreen( m_hWnd, (POINT*)&m_rcScreenRect.right );
        m_dwRenderWidth  = m_rcViewportRect.right;
        m_dwRenderHeight = m_rcViewportRect.bottom;

        // Create the primary surface
        D3DUtil_InitSurfaceDesc( ddsd, DDSD_CAPS );
        ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
        if( 0L == ( dwFlags & D3DFW_BACKBUFFER ) )
            ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE|DDSCAPS_3DDEVICE;

        if( FAILED( hr = m_pDD->CreateSurface( &ddsd, &m_pddsFrontBuffer, NULL ) ) )
        {
            if( hr != DDERR_OUTOFVIDEOMEMORY )
                return D3DFWERR_NOPRIMARY;
            return hr;
        }

        // Create a clipper object and attach it to the primary surface
        LPDIRECTDRAWCLIPPER pcClipper;
        if( FAILED( hr = m_pDD->CreateClipper( 0, &pcClipper, NULL ) ) )
            return D3DFWERR_NOCLIPPER;

        pcClipper->SetHWnd( 0, m_hWnd );
        m_pddsFrontBuffer->SetClipper( pcClipper );
        SAFE_RELEASE( pcClipper );

        if( dwFlags & D3DFW_BACKBUFFER )
        {
            // Create a backbuffer to render into
            ddsd.dwFlags        = DDSD_WIDTH | DDSD_HEIGHT | DDSD_CAPS;
            ddsd.dwWidth        = m_dwRenderWidth;
            ddsd.dwHeight       = m_dwRenderHeight;
            ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN|DDSCAPS_3DDEVICE;

            if( FAILED( hr = m_pDD->CreateSurface( &ddsd, &m_pddsBackBuffer, NULL ) ) )
            {
                if( hr != DDERR_OUTOFVIDEOMEMORY )
                    return D3DFWERR_NOBACKBUFFER;
                return hr;
            }
        }
        else
        {
            // Without a backbuffer the viewport is the window on the screen
            ClientToScreen( m_hWnd, (POINT*)&m_rcViewportRect.left );
            ClientToScreen( m_hWnd, (POINT*)&m_rcViewportRect.right );
        }
    }

    // Render into the backbuffer when there is one, otherwise into the primary
    if( dwFlags & D3DFW_BACKBUFFER )
        m_pddsRenderTarget = m_pddsBackBuffer;
    else
        m_pddsRenderTarget = m_pddsFrontBuffer;
    m_pddsRenderTarget->AddRef();

    return S_OK;
}

// FUNCTION: STARFLEETOP 0x006a83f0
HRESULT CD3DFramework::CreateZBuffer()
{
    HRESULT hr;

    // Devices with hidden surface removal of their own need no zbuffer
    if( m_ddDeviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ZBUFFERLESSHSR )
        return S_OK;

    // Setup the surface desc for the zbuffer, the size of the render target
    DDSURFACEDESC2 ddsd;
    D3DUtil_InitSurfaceDesc( ddsd, DDSD_WIDTH|DDSD_HEIGHT|DDSD_CAPS|DDSD_PIXELFORMAT );
    ddsd.ddsCaps.dwCaps = DDSCAPS_ZBUFFER | m_dwDeviceMemType;
    ddsd.dwWidth        = m_dwRenderWidth;
    ddsd.dwHeight       = m_dwRenderHeight;
    memcpy( &ddsd.ddpfPixelFormat, &m_ddpfZBuffer, sizeof(DDPIXELFORMAT) );

    // Create and attach a z-buffer
    if( FAILED( hr = m_pDD->CreateSurface( &ddsd, &m_pddsZBuffer, NULL ) ) )
    {
        if( hr != DDERR_OUTOFVIDEOMEMORY )
            return D3DFWERR_NOZBUFFER;
        return hr;
    }

    if( FAILED( m_pddsRenderTarget->AddAttachedSurface( m_pddsZBuffer ) ) )
        return D3DFWERR_NOZBUFFER;

    return S_OK;
}

// FUNCTION: STARFLEETOP 0x006a84b0
HRESULT CD3DFramework::ShowFrame()
{
    if( NULL == m_pddsFrontBuffer )
        return D3DFWERR_NOTINITIALIZED;

    // Without a backbuffer there is nothing to present; report whether the
    // primary surface has been lost
    if( NULL == m_pddsBackBuffer )
        return m_pddsFrontBuffer->IsLost();

    // In fullscreen mode, flip the backbuffer to the front
    if( m_bIsFullscreen )
        return m_pddsFrontBuffer->Flip( NULL, DDFLIP_WAIT );

    // In windowed mode, blit the backbuffer to the window on the screen
    return m_pddsFrontBuffer->Blt( &m_rcScreenRect, m_pddsBackBuffer,
                                   &m_rcViewportRect, DDBLT_WAIT, NULL );
}

// FUNCTION: STARFLEETOP 0x006a8500
HRESULT CD3DFramework::FlipToGDISurface( BOOL bDrawFrame )
{
    if( m_pDD && m_bIsFullscreen )
    {
        m_pDD->FlipToGDISurface();

        if( bDrawFrame )
        {
            DrawMenuBar( m_hWnd );
            RedrawWindow( m_hWnd, NULL, NULL, RDW_FRAME );
        }
    }

    return S_OK;
}

// FUNCTION: STARFLEETOP 0x006a8540
HRESULT CD3DFramework::RestoreSurfaces()
{
    // Restore the primary surface
    if( m_pddsFrontBuffer )
        if( m_pddsFrontBuffer->IsLost() )
            m_pddsFrontBuffer->Restore();

    // Restore the back buffer surface
    if( m_pddsBackBuffer )
        if( m_pddsBackBuffer->IsLost() )
            m_pddsBackBuffer->Restore();

    // Restore the z-buffer surface
    if( m_pddsZBuffer )
        if( m_pddsZBuffer->IsLost() )
            m_pddsZBuffer->Restore();

    return S_OK;
}

// FUNCTION: STARFLEETOP 0x006a85a0
VOID CD3DFramework::Move( INT x, INT y )
{
    if( FALSE == m_bIsFullscreen )
    {
        SetRect( &m_rcScreenRect, x, y, x + m_dwRenderWidth, y + m_dwRenderHeight );

        // Without a back buffer, render straight to the window's screen rect
        if( NULL == m_pddsBackBuffer )
            m_rcViewportRect = m_rcScreenRect;
    }
}
