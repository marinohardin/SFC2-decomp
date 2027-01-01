#ifndef DMP3D_DX6_D3DFRAME_H
#define DMP3D_DX6_D3DFRAME_H

// CD3DFramework and the DirectX 6 declarations it needs. Include it with STRICT defined before
// <windows.h>: the original's symbols have HWND as a pointer to HWND__.

#include <windows.h>
#include <ddraw.h>
#include <d3dtypes.h>
#include "dmp3d/dx6/ddraw6.h"

// PORT: the compiler's own headers are DirectX 5; the DirectX 6 headers the original was built
// against are not vendored, so the declarations it needs are written here from the documented
// DirectX 6 layout. The interfaces declare only the methods called so far.
typedef struct _D3DTRANSFORMCAPS
{
    DWORD dwSize;
    DWORD dwCaps;
} D3DTRANSFORMCAPS;

typedef struct _D3DLIGHTINGCAPS
{
    DWORD dwSize;
    DWORD dwCaps;
    DWORD dwLightingModel;
    DWORD dwNumLights;
} D3DLIGHTINGCAPS;

typedef struct _D3DPrimCaps
{
    DWORD dwSize;
    DWORD dwMiscCaps;
    DWORD dwRasterCaps;
    DWORD dwZCmpCaps;
    DWORD dwSrcBlendCaps;
    DWORD dwDestBlendCaps;
    DWORD dwAlphaCmpCaps;
    DWORD dwShadeCaps;
    DWORD dwTextureCaps;
    DWORD dwTextureFilterCaps;
    DWORD dwTextureBlendCaps;
    DWORD dwTextureAddressCaps;
    DWORD dwStippleWidth;
    DWORD dwStippleHeight;
} D3DPRIMCAPS;

// The DirectX 6 device description: the DirectX 5 one plus the fields from dwMaxTextureRepeat on.
typedef struct _D3DDeviceDesc
{
    DWORD            dwSize;
    DWORD            dwFlags;
    D3DCOLORMODEL    dcmColorModel;
    DWORD            dwDevCaps;
    D3DTRANSFORMCAPS dtcTransformCaps;
    BOOL             bClipping;
    D3DLIGHTINGCAPS  dlcLightingCaps;
    D3DPRIMCAPS      dpcLineCaps;
    D3DPRIMCAPS      dpcTriCaps;
    DWORD            dwDeviceRenderBitDepth;
    DWORD            dwDeviceZBufferBitDepth;
    DWORD            dwMaxBufferSize;
    DWORD            dwMaxVertexCount;
    DWORD            dwMinTextureWidth;
    DWORD            dwMinTextureHeight;
    DWORD            dwMaxTextureWidth;
    DWORD            dwMaxTextureHeight;
    DWORD            dwMinStippleWidth;
    DWORD            dwMaxStippleWidth;
    DWORD            dwMinStippleHeight;
    DWORD            dwMaxStippleHeight;
    DWORD            dwMaxTextureRepeat;
    DWORD            dwMaxTextureAspectRatio;
    DWORD            dwMaxAnisotropy;
    D3DVALUE         dvGuardBandLeft;
    D3DVALUE         dvGuardBandTop;
    D3DVALUE         dvGuardBandRight;
    D3DVALUE         dvGuardBandBottom;
    D3DVALUE         dvExtentsAdjust;
    DWORD            dwStencilCaps;
    DWORD            dwFVFCaps;
    DWORD            dwTextureOpCaps;
    WORD             wMaxTextureBlendStages;
    WORD             wMaxSimultaneousTextures;
} D3DDEVICEDESC;

typedef struct _D3DFINDDEVICESEARCH
{
    DWORD         dwSize;
    DWORD         dwFlags;
    BOOL          bHardware;
    D3DCOLORMODEL dcmColorModel;
    GUID          guid;
    DWORD         dwCaps;
    D3DPRIMCAPS   dpcPrimCaps;
} D3DFINDDEVICESEARCH;

typedef struct _D3DFINDDEVICERESULT
{
    DWORD         dwSize;
    GUID          guid;
    D3DDEVICEDESC ddHwDesc;
    D3DDEVICEDESC ddSwDesc;
} D3DFINDDEVICERESULT;

#define D3DFDS_GUID 0x00000002L
#define DDPF_STENCILBUFFER 0x00004000L
#define D3DPRASTERCAPS_ZBUFFERLESSHSR 0x00008000L
#define D3DPCMPCAPS_GREATER 0x00000010L
#define D3DPCMPCAPS_GREATEREQUAL 0x00000040L
typedef HRESULT (CALLBACK* LPD3DENUMPIXELFORMATSCALLBACK)(DDPIXELFORMAT*, LPVOID);

struct IDirectDrawSurface4;
struct IDirect3DDevice3;
struct IDirect3DViewport3;
typedef HRESULT (FAR PASCAL *LPDDENUMMODESCALLBACK2)(struct _DDSURFACEDESC2 FAR*, LPVOID);
typedef HRESULT (FAR PASCAL *LPDDENUMSURFACESCALLBACK2)(IDirectDrawSurface4 FAR*,
                                                         struct _DDSURFACEDESC2 FAR*, LPVOID);

struct IDirectDraw4 : public IUnknown
{
    STDMETHOD(Compact)(THIS) PURE;
    STDMETHOD(CreateClipper)(THIS_ DWORD, LPDIRECTDRAWCLIPPER FAR*, IUnknown FAR*) PURE;
    STDMETHOD(CreatePalette)(THIS_ DWORD, LPPALETTEENTRY, LPDIRECTDRAWPALETTE FAR*,
                             IUnknown FAR*) PURE;
    STDMETHOD(CreateSurface)(THIS_ struct _DDSURFACEDESC2 FAR*, IDirectDrawSurface4 FAR* FAR*,
                             IUnknown FAR*) PURE;
    STDMETHOD(DuplicateSurface)(THIS_ IDirectDrawSurface4 FAR*,
                                IDirectDrawSurface4 FAR* FAR*) PURE;
    STDMETHOD(EnumDisplayModes)(THIS_ DWORD, struct _DDSURFACEDESC2 FAR*, LPVOID,
                                LPDDENUMMODESCALLBACK2) PURE;
    STDMETHOD(EnumSurfaces)(THIS_ DWORD, struct _DDSURFACEDESC2 FAR*, LPVOID,
                            LPDDENUMSURFACESCALLBACK2) PURE;
    STDMETHOD(FlipToGDISurface)(THIS) PURE;
    STDMETHOD(GetCaps)(THIS_ LPDDCAPS, LPDDCAPS) PURE;
    STDMETHOD(GetDisplayMode)(THIS_ struct _DDSURFACEDESC2 FAR*) PURE;
    STDMETHOD(GetFourCCCodes)(THIS_ LPDWORD, LPDWORD) PURE;
    STDMETHOD(GetGDISurface)(THIS_ IDirectDrawSurface4 FAR* FAR*) PURE;
    STDMETHOD(GetMonitorFrequency)(THIS_ LPDWORD) PURE;
    STDMETHOD(GetScanLine)(THIS_ LPDWORD) PURE;
    STDMETHOD(GetVerticalBlankStatus)(THIS_ LPBOOL) PURE;
    STDMETHOD(Initialize)(THIS_ GUID FAR*) PURE;
    STDMETHOD(RestoreDisplayMode)(THIS) PURE;
    STDMETHOD(SetCooperativeLevel)(THIS_ HWND, DWORD) PURE;
    STDMETHOD(SetDisplayMode)(THIS_ DWORD, DWORD, DWORD, DWORD, DWORD) PURE;
};

struct IDirectDrawSurface4 : public IUnknown
{
    STDMETHOD(AddAttachedSurface)(THIS_ IDirectDrawSurface4*) PURE;
    STDMETHOD(AddOverlayDirtyRect)(THIS_ LPRECT) PURE;
    STDMETHOD(Blt)(THIS_ LPRECT, IDirectDrawSurface4*, LPRECT, DWORD, LPDDBLTFX) PURE;
    STDMETHOD(BltBatch)(THIS_ LPDDBLTBATCH, DWORD, DWORD) PURE;
    STDMETHOD(BltFast)(THIS_ DWORD, DWORD, IDirectDrawSurface4*, LPRECT, DWORD) PURE;
    STDMETHOD(DeleteAttachedSurface)(THIS_ DWORD, IDirectDrawSurface4*) PURE;
    STDMETHOD(EnumAttachedSurfaces)(THIS_ LPVOID, LPDDENUMSURFACESCALLBACK2) PURE;
    STDMETHOD(EnumOverlayZOrders)(THIS_ DWORD, LPVOID, LPDDENUMSURFACESCALLBACK2) PURE;
    STDMETHOD(Flip)(THIS_ IDirectDrawSurface4*, DWORD) PURE;
    STDMETHOD(GetAttachedSurface)(THIS_ DDSCAPS2*, IDirectDrawSurface4**) PURE;
    STDMETHOD(GetBltStatus)(THIS_ DWORD) PURE;
    STDMETHOD(GetCaps)(THIS_ DDSCAPS2*) PURE;
    STDMETHOD(GetClipper)(THIS_ LPDIRECTDRAWCLIPPER*) PURE;
    STDMETHOD(GetColorKey)(THIS_ DWORD, LPDDCOLORKEY) PURE;
    STDMETHOD(GetDC)(THIS_ HDC*) PURE;
    STDMETHOD(GetFlipStatus)(THIS_ DWORD) PURE;
    STDMETHOD(GetOverlayPosition)(THIS_ LPLONG, LPLONG) PURE;
    STDMETHOD(GetPalette)(THIS_ LPDIRECTDRAWPALETTE*) PURE;
    STDMETHOD(GetPixelFormat)(THIS_ LPDDPIXELFORMAT) PURE;
    STDMETHOD(GetSurfaceDesc)(THIS_ struct _DDSURFACEDESC2*) PURE;
    STDMETHOD(Initialize)(THIS_ LPDIRECTDRAW, struct _DDSURFACEDESC2*) PURE;
    STDMETHOD(IsLost)(THIS) PURE;
    STDMETHOD(Lock)(THIS_ LPRECT, struct _DDSURFACEDESC2*, DWORD, HANDLE) PURE;
    STDMETHOD(ReleaseDC)(THIS_ HDC) PURE;
    STDMETHOD(Restore)(THIS) PURE;
    STDMETHOD(SetClipper)(THIS_ LPDIRECTDRAWCLIPPER) PURE;
};

struct IDirect3D3 : public IUnknown
{
    STDMETHOD(EnumDevices)(THIS_ LPVOID, LPVOID) PURE;
    STDMETHOD(CreateLight)(THIS_ LPVOID, IUnknown*) PURE;
    STDMETHOD(CreateMaterial)(THIS_ LPVOID, IUnknown*) PURE;
    STDMETHOD(CreateViewport)(THIS_ IDirect3DViewport3**, IUnknown*) PURE;
    STDMETHOD(FindDevice)(THIS_ D3DFINDDEVICESEARCH*, D3DFINDDEVICERESULT*) PURE;
    STDMETHOD(CreateDevice)(THIS_ REFCLSID, IDirectDrawSurface4*, IDirect3DDevice3**,
                            IUnknown*) PURE;
    STDMETHOD(CreateVertexBuffer)(THIS_ LPVOID, LPVOID*, DWORD, IUnknown*) PURE;
    STDMETHOD(EnumZBufferFormats)(THIS_ REFCLSID, LPD3DENUMPIXELFORMATSCALLBACK, LPVOID) PURE;
};

struct IDirect3DDevice3 : public IUnknown
{
    STDMETHOD(GetCaps)(THIS_ D3DDEVICEDESC*, D3DDEVICEDESC*) PURE;
    STDMETHOD(GetStats)(THIS_ LPVOID) PURE;
    STDMETHOD(AddViewport)(THIS_ IDirect3DViewport3*) PURE;
    STDMETHOD(DeleteViewport)(THIS_ IDirect3DViewport3*) PURE;
    STDMETHOD(NextViewport)(THIS_ IDirect3DViewport3*, IDirect3DViewport3**, DWORD) PURE;
    STDMETHOD(EnumTextureFormats)(THIS_ LPVOID, LPVOID) PURE;
    STDMETHOD(BeginScene)(THIS) PURE;
    STDMETHOD(EndScene)(THIS) PURE;
    STDMETHOD(GetDirect3D)(THIS_ IDirect3D3**) PURE;
    STDMETHOD(SetCurrentViewport)(THIS_ IDirect3DViewport3*) PURE;
    STDMETHOD(GetCurrentViewport)(THIS_ IDirect3DViewport3**) PURE;
    STDMETHOD(SetRenderTarget)(THIS_ IDirectDrawSurface4*, DWORD) PURE;
    STDMETHOD(GetRenderTarget)(THIS_ IDirectDrawSurface4**) PURE;
    STDMETHOD(Begin)(THIS_ D3DPRIMITIVETYPE, DWORD, DWORD) PURE;
    STDMETHOD(BeginIndexed)(THIS_ D3DPRIMITIVETYPE, DWORD, LPVOID, DWORD, DWORD) PURE;
    STDMETHOD(Vertex)(THIS_ LPVOID) PURE;
    STDMETHOD(Index)(THIS_ WORD) PURE;
    STDMETHOD(End)(THIS_ DWORD) PURE;
    STDMETHOD(GetRenderState)(THIS_ D3DRENDERSTATETYPE, LPDWORD) PURE;
    STDMETHOD(SetRenderState)(THIS_ D3DRENDERSTATETYPE, DWORD) PURE;
    STDMETHOD(GetLightState)(THIS_ D3DLIGHTSTATETYPE, LPDWORD) PURE;
    STDMETHOD(SetLightState)(THIS_ D3DLIGHTSTATETYPE, DWORD) PURE;
    STDMETHOD(SetTransform)(THIS_ D3DTRANSFORMSTATETYPE, LPD3DMATRIX) PURE;
    STDMETHOD(GetTransform)(THIS_ D3DTRANSFORMSTATETYPE, LPD3DMATRIX) PURE;
    STDMETHOD(MultiplyTransform)(THIS_ D3DTRANSFORMSTATETYPE, LPD3DMATRIX) PURE;
    STDMETHOD(DrawPrimitive)(THIS_ D3DPRIMITIVETYPE, DWORD, LPVOID, DWORD, DWORD) PURE;
    STDMETHOD(DrawIndexedPrimitive)(THIS_ D3DPRIMITIVETYPE, DWORD, LPVOID, DWORD, LPWORD, DWORD, DWORD) PURE;
    STDMETHOD(SetClipStatus)(THIS_ LPD3DCLIPSTATUS) PURE;
    STDMETHOD(GetClipStatus)(THIS_ LPD3DCLIPSTATUS) PURE;
    STDMETHOD(DrawPrimitiveStrided)(THIS_ D3DPRIMITIVETYPE, DWORD, LPVOID, DWORD, DWORD) PURE;
    STDMETHOD(DrawIndexedPrimitiveStrided)(THIS_ D3DPRIMITIVETYPE, DWORD, LPVOID, DWORD, LPWORD, DWORD, DWORD) PURE;
    STDMETHOD(DrawPrimitiveVB)(THIS_ D3DPRIMITIVETYPE, LPVOID, DWORD, DWORD, DWORD) PURE;
    STDMETHOD(DrawIndexedPrimitiveVB)(THIS_ D3DPRIMITIVETYPE, LPVOID, LPWORD, DWORD, DWORD) PURE;
    STDMETHOD(ComputeSphereVisibility)(THIS_ LPD3DVECTOR, LPD3DVALUE, DWORD, DWORD, LPDWORD) PURE;
    STDMETHOD(GetTexture)(THIS_ DWORD, IUnknown**) PURE;
    STDMETHOD(SetTexture)(THIS_ DWORD, IUnknown*) PURE;
    STDMETHOD(GetTextureStageState)(THIS_ DWORD, DWORD, LPDWORD) PURE;
    STDMETHOD(SetTextureStageState)(THIS_ DWORD, DWORD, DWORD) PURE;
    STDMETHOD(ValidateDevice)(THIS_ LPDWORD) PURE;
};

struct IDirect3DViewport3 : public IUnknown
{
    STDMETHOD(Initialize)(THIS_ LPVOID) PURE;
    STDMETHOD(GetViewport)(THIS_ LPD3DVIEWPORT) PURE;
    STDMETHOD(SetViewport)(THIS_ LPD3DVIEWPORT) PURE;
    STDMETHOD(TransformVertices)(THIS_ DWORD, LPD3DTRANSFORMDATA, DWORD, LPDWORD) PURE;
    STDMETHOD(LightElements)(THIS_ DWORD, LPD3DLIGHTDATA) PURE;
    STDMETHOD(SetBackground)(THIS_ D3DMATERIALHANDLE) PURE;
    STDMETHOD(GetBackground)(THIS_ LPD3DMATERIALHANDLE, LPBOOL) PURE;
    STDMETHOD(SetBackgroundDepth)(THIS_ LPDIRECTDRAWSURFACE) PURE;
    STDMETHOD(GetBackgroundDepth)(THIS_ LPDIRECTDRAWSURFACE*, LPBOOL) PURE;
    STDMETHOD(Clear)(THIS_ DWORD, LPD3DRECT, DWORD) PURE;
    STDMETHOD(AddLight)(THIS_ IUnknown*) PURE;
    STDMETHOD(DeleteLight)(THIS_ IUnknown*) PURE;
    STDMETHOD(NextLight)(THIS_ IUnknown*, IUnknown**, DWORD) PURE;
    STDMETHOD(GetViewport2)(THIS_ LPD3DVIEWPORT2) PURE;
    STDMETHOD(SetViewport2)(THIS_ LPD3DVIEWPORT2) PURE;
    STDMETHOD(SetBackgroundDepth2)(THIS_ IDirectDrawSurface4*) PURE;
    STDMETHOD(GetBackgroundDepth2)(THIS_ IDirectDrawSurface4**, LPBOOL) PURE;
    STDMETHOD(Clear2)(THIS_ DWORD, LPD3DRECT, DWORD, D3DCOLOR, D3DVALUE, DWORD) PURE;
};

VOID D3DUtil_InitViewport( D3DVIEWPORT2& vp, DWORD dwWidth, DWORD dwHeight );

#define SAFE_RELEASE(p) { if(p) { (p)->Release(); (p)=NULL; } }

#define D3DFW_FULLSCREEN         0x00000001
#define D3DFWERR_INITIALIZATIONFAILED 0x82000000
#define D3DFW_ZBUFFER            0x00000004
#define D3DFWERR_NODIRECTDRAW    0x82000001
#define D3DFWERR_COULDNTSETCOOPLEVEL 0x82000002
// PORT: the DirectX 5 headers have no IDirectDraw4 interface identifier.
// {9C59509A-39BD-11D1-8C4A-00C04FD930C5}
static const GUID IID_IDirectDraw4 =
    { 0x9c59509a, 0x39bd, 0x11d1, { 0x8c, 0x4a, 0x00, 0xc0, 0x4f, 0xd9, 0x30, 0xc5 } };
#define D3DFWERR_NODIRECT3D      0x82000003
#define D3DFWERR_NO3DDEVICE      0x82000004
#define D3DFWERR_NOZBUFFER       0x82000005
// HYPOTHESIS: the sample framework's flag for a zbuffer with stencil; 0x8 asks for one here.
#define D3DFW_STENCILBUFFER      0x00000008
// PORT: the DirectX 5 headers have no IDirect3D3 interface identifier.
// {BB223240-E72B-11D0-A9B4-00AA00C0993E}
static const GUID IID_IDirect3D3 =
    { 0xbb223240, 0xe72b, 0x11d0, { 0xa9, 0xb4, 0x00, 0xaa, 0x00, 0xc0, 0x99, 0x3e } };
HRESULT WINAPI EnumZBufferFormatsCallback( DDPIXELFORMAT* pddpf, VOID* pddpfDesired );
#define D3DFWERR_NOVIEWPORT      0x82000006
#define D3DFWERR_NOPRIMARY       0x82000007
#define D3DFWERR_NOCLIPPER       0x82000008
#define D3DFWERR_BADDISPLAYMODE  0x82000009
#define D3DFWERR_NOBACKBUFFER    0x8200000a
#define D3DFWERR_NONZEROREFCOUNT 0x8200000b
#define D3DFWERR_NOTINITIALIZED  0x8200000e
// HYPOTHESIS: the framework's flag for a separate backbuffer; 0x2 asks for one here.
#define D3DFW_BACKBUFFER         0x00000002
// PORT: the DirectX 5 headers have no DDSDM_STANDARDVGAMODE.
#define DDSDM_STANDARDVGAMODE    0x00000001
VOID D3DUtil_InitSurfaceDesc( DDSURFACEDESC2& ddsd, DWORD dwFlags=0, DWORD dwCaps=0 );
#define D3DFWERR_INVALIDMODE     0x8200000d
typedef IDirectDraw4*        LPDIRECTDRAW4;
typedef IDirectDrawSurface4* LPDIRECTDRAWSURFACE4;
typedef IDirect3D3*          LPDIRECT3D3;
typedef IDirect3DDevice3*    LPDIRECT3DDEVICE3;
typedef IDirect3DViewport3*  LPDIRECT3DVIEWPORT3;

// The framework class of the DirectX 6 SDK samples, as linked into the dmp3D library.
class CD3DFramework
{
    // Internal variables for the framework class
    HWND                 m_hWnd;               // The window object
    BOOL                 m_bIsFullscreen;      // Fullscreen vs. windowed
    DWORD                m_dwRenderWidth;      // Dimensions of the render target
    DWORD                m_dwRenderHeight;
    RECT                 m_rcScreenRect;       // Screen rect for window
    RECT                 m_rcViewportRect;     // Offscreen rect for VPort
    LPDIRECTDRAWSURFACE4 m_pddsFrontBuffer;    // The primary surface
    LPDIRECTDRAWSURFACE4 m_pddsBackBuffer;     // The backbuffer surface
    LPDIRECTDRAWSURFACE4 m_pddsRenderTarget;   // The render target surface
    LPDIRECTDRAWSURFACE4 m_pddsZBuffer;        // The zbuffer surface
    LPDIRECT3DDEVICE3    m_pd3dDevice;         // The D3D device
    LPDIRECT3DVIEWPORT3  m_pvViewport;         // The D3D viewport
    LPDIRECTDRAW4        m_pDD;                // The DirectDraw object
    LPDIRECT3D3          m_pD3D;               // The Direct3D object
    D3DDEVICEDESC        m_ddDeviceDesc;
    DWORD                m_dwDeviceMemType;
    DDPIXELFORMAT        m_ddpfZBuffer;

    HRESULT CreateEnvironment( GUID*, GUID*, DDSURFACEDESC2*, DWORD );
    HRESULT CreateDirectDraw( GUID*, DWORD );
    HRESULT CreateDirect3D( GUID*, DWORD );
    HRESULT CreateBuffers( DDSURFACEDESC2*, DWORD );
    HRESULT CreateZBuffer();

public:
    CD3DFramework();
    ~CD3DFramework();
    HRESULT DestroyObjects();
    HRESULT Initialize( HWND, GUID*, GUID*, DDSURFACEDESC2*, DWORD );
    HRESULT ShowFrame();
    HRESULT FlipToGDISurface( BOOL bDrawFrame );
    HRESULT RestoreSurfaces();
    VOID    Move( INT x, INT y );

    // HYPOTHESIS: inline accessors; tD3DViewMgr::mInitD3D (0x0069d3f0) reads these members.
    LPDIRECTDRAWSURFACE4 GetFrontBuffer() { return m_pddsFrontBuffer; }
    LPDIRECTDRAWSURFACE4 GetBackBuffer()  { return m_pddsBackBuffer; }
    LPDIRECT3DDEVICE3    GetD3DDevice()   { return m_pd3dDevice; }
    LPDIRECT3DVIEWPORT3  GetViewport()    { return m_pvViewport; }
    LPDIRECTDRAW4        GetDirectDraw()  { return m_pDD; }
};
typedef char CD3DFramework_size_is_0x170[ sizeof( CD3DFramework ) == 0x170 ? 1 : -1 ];

#endif
