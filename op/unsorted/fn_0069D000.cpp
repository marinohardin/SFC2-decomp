#define STRICT
#define tView3D_multipass_textures   // MATCH-ONLY: the enum of mSetupTexture (tApp3dBase.h, tD3DViewMgr.h)
#include <windows.h>
#include <string.h>
#include "dmp3d/dx6/d3dframe.h"
#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tGLSurfMgr.h"
#include "unsorted/tDDSurface.h"

// HYPOTHESIS: small accessors of tGLPixFmt that the original inlined; tGLPixFmt.h does not
// declare them and no symbol names them.
inline tGLPixFmt::ePixFmtID PixFmtID(const tGLPixFmt &pixFmt)
{
	return pixFmt.field_0034;
}

inline unsigned long PixFmtBits(const tGLPixFmt &pixFmt)
{
	return pixFmt.field_0038;
}

inline unsigned long PixFmtMask(const tGLPixFmt &pixFmt, int component)
{
	return pixFmt.field_0004[component].field_0000;
}

inline unsigned char PixFmtIsValid(const tGLPixFmt &pixFmt)
{
	return pixFmt.field_0034 != 0 && pixFmt.field_0038 != 0;
}

// FUNCTION: STARFLEETOP 0x0069d080
tGLSurface *tD3DViewSurfMgr::mCreateSurface(const tGLPixFmt &pixFmt, unsigned int width, unsigned int height, unsigned char bMakeNative)
{
	if (!bMakeNative)
		return tGLSurfMgr::mCreateSurface(pixFmt, width, height, 0);

	if (width == 0)
	{
		field_0004 = 8;
		return 0;
	}
	if (height == 0)
	{
		field_0004 = 9;
		return 0;
	}
	if (!PixFmtIsValid(pixFmt))
	{
		field_0004 = 7;
		return 0;
	}

	field_0004 = 7;

	LPDIRECTDRAWSURFACE surface;
	DDSURFACEDESC2 ddsd;
	for (int i = 0; i < 2; i++)
	{
		memset(&ddsd, 0, sizeof(ddsd));
		ddsd.dwSize = sizeof(ddsd);
		ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
		ddsd.dwWidth = width;
		ddsd.dwHeight = height;
		ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | (i == 0 ? DDSCAPS_VIDEOMEMORY : DDSCAPS_SYSTEMMEMORY);
		ddsd.ddpfPixelFormat.dwSize = sizeof(ddsd.ddpfPixelFormat);
		if (PixFmtID(pixFmt) == 1)
		{
			ddsd.ddpfPixelFormat.dwFlags = DDPF_PALETTEINDEXED8;
		}
		else
		{
			ddsd.ddpfPixelFormat.dwFlags = DDPF_RGB;
			ddsd.ddpfPixelFormat.dwRBitMask = PixFmtMask(pixFmt, 0);
			ddsd.ddpfPixelFormat.dwGBitMask = PixFmtMask(pixFmt, 1);
			ddsd.ddpfPixelFormat.dwBBitMask = PixFmtMask(pixFmt, 2);
			ddsd.ddpfPixelFormat.dwRGBAlphaBitMask = PixFmtMask(pixFmt, 3);
		}
		ddsd.ddpfPixelFormat.dwRGBBitCount = PixFmtBits(pixFmt);

		if (((LPDIRECTDRAW)field_000c)->CreateSurface((LPDDSURFACEDESC)&ddsd, &surface, NULL) == DD_OK)
		{
			memset(&ddsd, 0, sizeof(ddsd));
			ddsd.dwSize = sizeof(ddsd);
			if (surface->GetSurfaceDesc((LPDDSURFACEDESC)&ddsd) != DD_OK)
			{
				surface->Release();
				field_0004 = 7;
				return 0;
			}

			tDDSurface *ddSurface = new tDDSurface;
			if (!ddSurface)
			{
				surface->Release();
				field_0004 = 4;
				return 0;
			}
			ddSurface->fn_006a7760(surface, &ddsd, 1);
			return ddSurface;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069d2b0
void tD3DViewMgr::mResetDataMembers()
{
	field_3c34 = 3;
	field_3c3c = 3;
	field_3c28 = 0;
	field_3c2c = 1;
	field_3c30 = 0;
	field_3c38 = 0xff000000;
	field_3c40 = 0;
	field_3c41 = 0;
	field_3c42 = 0;
	SetRect((RECT *)field_3c44, 0, 0, 0, 0);
	field_3c54 = 0;
	memset(field_3c58, 0, sizeof(field_3c58));
	memset(field_3d54, 0, sizeof(field_3d54));
	memset(field_3e50, 0, sizeof(field_3e50));
	field_3f4c = -1;
	field_3f50 = -1;
	field_3f58 = -1;
	field_3f5c = -1;
	field_3f54 = 0;
	memset(slots, 0, sizeof(slots));
	formats = 0;
	field_7f64 = 0;
	field_8004 = 0;
	field_8009 = 0;
	field_8008 = 1;
	field_800c = 0;
}

// FUNCTION: STARFLEETOP 0x0069d3a0
const char *tD3DViewMgr::mGetView3DName()
{
	return "Direct3D";
}

// FUNCTION: STARFLEETOP 0x0069d3b0
unsigned long tD3DViewMgr::mGetCaps()
{
	unsigned long caps = 0xe;
	if (((D3DDEVICEDESC *)field_3d54)->dwFlags)
		caps = 0x2e;
	if (field_3c42)
	{
		caps |= 1;
		if (((D3DDEVICEDESC *)field_3c58)->dpcTriCaps.dwMiscCaps & 0x2)    // z writes can be masked
			caps |= 0x10;
	}
	return caps;
}

// FUNCTION: STARFLEETOP 0x0069d3e0
tDDraw *tD3DViewMgr::fn_0069d3e0( void )
{
	return (tDDraw *)field_3c54->GetDirectDraw();
}

// MATCH-ONLY: the original inlined tGLRectI::mWidth and mHeight (0x006a2220, 0x006a2240) here;
// tGLRectI.h only declares them.
inline int RectWidth(const tGLRectI &rect)
{
	int width = rect.right - rect.left;
	return width < 0 ? 0 : width;
}

inline int RectHeight(const tGLRectI &rect)
{
	int height = rect.bottom - rect.top;
	return height < 0 ? 0 : height;
}

// The original's object keeps these three as file statics. MATCH-ONLY: the last two have external
// linkage, because unsorted/tD3DViewMgr.cpp holds functions of the same object that use them.
unsigned long fCurrZCmpFunc = D3DCMP_LESSEQUAL;    // 0x00884134; HYPOTHESIS: the initial value
unsigned long fZEnabled;    // 0x00884138
unsigned long fZWriteEnabled;    // 0x0088413c

// Both are expanded twice in mInitD3D. HYPOTHESIS: the names; the original has no copy of either.
inline int ReadRegistryValue(HKEY key, const char *name, unsigned long &value)
{
	DWORD size = sizeof(DWORD);
	DWORD type = REG_DWORD;
	DWORD data = 0;
	if (RegQueryValueEx(key, name, NULL, &type, (LPBYTE)&data, &size) == ERROR_SUCCESS)
	{
		value = data;
		return 1;
	}
	return 0;
}

inline bool WantTopmost()
{
	bool topmost = true;
	HKEY key;
	if (RegOpenKeyEx(HKEY_CURRENT_USER, "SOFTWARE\\Quicksilver\\Debug", 0, KEY_READ, &key) == ERROR_SUCCESS)
	{
		unsigned long value;
		int found = ReadRegistryValue(key, "notopmost", value);
		RegCloseKey(key);
		if (found)
			topmost = value == 0;
	}
	return topmost;
}

inline bool HasZBufferLessHSR(const D3DDEVICEDESC &desc)
{
	return (desc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ZBUFFERLESSHSR) != 0;
}

// tD3DViewMgr.h cannot name the DirectX 6 types of these members.
#define D3D_DEVICE ((LPDIRECT3DDEVICE3)field_7f64)
#define CHOSEN_CAPS (*(D3DDEVICEDESC *)field_3c58)
#define HARDWARE_CAPS (*(D3DDEVICEDESC *)field_3d54)
#define SOFTWARE_CAPS (*(D3DDEVICEDESC *)field_3e50)

// HYPOTHESIS: not exact. The function index cuts the original after its catch block (744 of 2238
// bytes; 0x0069d6f8 and 0x0069d6fb are its tail), so the score is of the first part only. Over
// the whole body what differs is registers, the stack slots of front, back and the two new
// surfaces, and the order that follows from them. The original clears edi before its first store,
// as with a local set to 0 at the top that has no stack slot; which local that is, is not known.
// Built and compared by instruction, each scoring lower here because the shifted code no longer
// lines up with the cut original:
// - `value` in WantTopmost starts at 0: the original does not load it when the query fails.
// - A helper that returns the value read, or 0, with WantTopmost testing it against 0, gives the
//   first expansion's registers, its `xor esi, esi` after the failed query, and `or al, 4`.
// - With that, an int set to 0 at the top, set to 1 on success and tested before mDoneD3D gives
//   the original's start up to GetWindowRect but for one store of it (and 4 bytes of frame).
// - Still open: the original reloads hWnd into eax and pushes immediate zeros for SetWindowPos.
// FUNCTION: STARFLEETOP 0x0069d3f0
unsigned char tD3DViewMgr::mInitD3D(HWND__ *hWnd, _GUID *driver, _GUID *device, _DDSURFACEDESC2 *mode, unsigned char windowed, unsigned char zBuffer)
{
	fHWnd = hWnd;
	field_3c41 = windowed;
	field_3c42 = zBuffer != 0;
	fZEnabled = field_3c42;
	fZWriteEnabled = field_3c42;
	field_3c40 = 0;
	GetWindowRect(hWnd, (RECT *)field_3c44);

	field_3c54 = new CD3DFramework;
	if (field_3c54)
	{
		DWORD flags = 0x12;
		if (!windowed)
		{
			flags = 0x13;
			if (GetWindowLong(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST)
			{
				field_3c40 = 0;
			}
			else
			{
				if (WantTopmost())
				{
					field_3c40 = 1;
					SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOOWNERZORDER);
				}
				else
				{
					flags = 0x33;
				}
			}
		}
		if (field_3c42)
			flags |= D3DFW_ZBUFFER;

		if (WantTopmost() && (flags & D3DFW_FULLSCREEN) && driver)
		{
			LPDIRECTDRAW dd = 0;
			LPDIRECTDRAW4 dd4 = 0;
			try
			{
				HRESULT hr;
				if ((hr = DirectDrawCreate(NULL, &dd, NULL)) != DD_OK)
					throw hr;
				if ((hr = dd->QueryInterface(IID_IDirectDraw4, (void **)&dd4)) != DD_OK)
					throw hr;
				dd->Release();
				dd = 0;
				if ((hr = dd4->SetCooperativeLevel(fHWnd, DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT | DDSCL_EXCLUSIVE)) != DD_OK)
					throw hr;
				if ((hr = dd4->SetDisplayMode(mode->dwWidth, mode->dwHeight, mode->ddpfPixelFormat.dwRGBBitCount, 0, 0)) != DD_OK)
				{
					dd4->SetCooperativeLevel(fHWnd, DDSCL_NORMAL);
					throw hr;
				}
				field_8004 = dd4;
			}
			catch (HRESULT err)
			{
				if (dd4)
					dd4->Release();
				if (dd)
					dd->Release();
			}
		}

		if (field_3c54->Initialize(fHWnd, driver, device, mode, flags) == S_OK)
		{
			field_7f64 = (tD3DViewMgr_Dev *)field_3c54->GetD3DDevice();
			field_1f4c.field_1cc0 = field_7f64;

			memset(&CHOSEN_CAPS, 0, sizeof(D3DDEVICEDESC));
			memset(&HARDWARE_CAPS, 0, sizeof(D3DDEVICEDESC));
			memset(&SOFTWARE_CAPS, 0, sizeof(D3DDEVICEDESC));
			HARDWARE_CAPS.dwSize = sizeof(D3DDEVICEDESC);
			SOFTWARE_CAPS.dwSize = sizeof(D3DDEVICEDESC);
			if (D3D_DEVICE->GetCaps(&HARDWARE_CAPS, &SOFTWARE_CAPS) == DD_OK)
			{
				CHOSEN_CAPS = HARDWARE_CAPS.dwFlags ? HARDWARE_CAPS : SOFTWARE_CAPS;

				fOldWndProc = (WNDPROC)GetWindowLong(fHWnd, GWL_WNDPROC);
				SetWindowLong(fHWnd, GWL_WNDPROC, (LONG)mWndProcStub);

				LPDIRECTDRAWSURFACE4 front = field_3c54->GetFrontBuffer();
				LPDIRECTDRAWSURFACE4 back = field_3c54->GetBackBuffer();
				if (front && back)
				{
					DDSURFACEDESC2 frontDesc;
					D3DUtil_InitSurfaceDesc(frontDesc);
					if (front->GetSurfaceDesc(&frontDesc) == DD_OK)
					{
						DDSURFACEDESC2 backDesc;
						D3DUtil_InitSurfaceDesc(backDesc);
						if (back->GetSurfaceDesc(&backDesc) == DD_OK)
						{
							tDDSurface *frontSurface = new tDDSurface;
							tDDSurface *backSurface = new tDDSurface;
							if (!frontSurface || !backSurface)
							{
								if (frontSurface)
									delete frontSurface;
								else if (backSurface)
									delete backSurface;
							}
							else
							{
								frontSurface->fn_006a7760((LPDIRECTDRAWSURFACE)front, &frontDesc, 0);
								backSurface->fn_006a7760((LPDIRECTDRAWSURFACE)back, &backDesc, 0);
								field_3c10.field_000c = field_3c54->GetDirectDraw();
								field_3c10.field_0010 = frontSurface;
								field_3c10.field_0014 = backSurface;

								D3DVIEWPORT2 vp;
								memset(&vp, 0, sizeof(vp));
								vp.dwSize = sizeof(vp);
								vp.dwWidth = RectWidth(backSurface->mGetBounds());
								vp.dwHeight = RectHeight(backSurface->mGetBounds());
								vp.dvMinZ = 0;
								vp.dvMaxZ = 1.0f;
								vp.dvClipX = 0;
								vp.dvClipY = 0;
								vp.dvClipWidth = (float)vp.dwWidth;
								vp.dvClipHeight = (float)vp.dwHeight;
								if (field_3c54->GetViewport()->SetViewport2(&vp) == DD_OK)
								{
									mInitTextures();

									// The stage and state numbers are DirectX 6's.
									if (field_8009)
									{
										D3D_DEVICE->SetTextureStageState(0, 2, 2);
										D3D_DEVICE->SetTextureStageState(0, 1, 7);
										D3D_DEVICE->SetTextureStageState(0, 3, 0);
										D3D_DEVICE->SetTextureStageState(0, 5, 2);
										D3D_DEVICE->SetTextureStageState(0, 4, 2);
										D3D_DEVICE->SetTextureStageState(1, 2, 2);
										D3D_DEVICE->SetTextureStageState(1, 1, 4);
										D3D_DEVICE->SetTextureStageState(1, 3, 1);
										D3D_DEVICE->SetTextureStageState(1, 5, 2);
										D3D_DEVICE->SetTextureStageState(1, 4, 2);
										D3D_DEVICE->SetTextureStageState(2, 1, 1);
										D3D_DEVICE->SetTextureStageState(2, 4, 1);
									}
									else
									{
										vfunction54(0);
									}

									if (HARDWARE_CAPS.dwFlags)
									{
										D3D_DEVICE->SetTextureStageState(0, 17, 2);
										D3D_DEVICE->SetTextureStageState(0, 16, 2);
										D3D_DEVICE->SetTextureStageState(1, 17, 2);
										D3D_DEVICE->SetTextureStageState(1, 16, 2);
									}
									else
									{
										D3D_DEVICE->SetTextureStageState(0, 17, 1);
										D3D_DEVICE->SetTextureStageState(0, 16, 1);
										D3D_DEVICE->SetTextureStageState(1, 17, 1);
										D3D_DEVICE->SetTextureStageState(1, 16, 1);
									}

									// HYPOTHESIS: the first three pairs; no code stores them.
									static unsigned long states[][2] =
									{
										{ D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE },
										{ D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD },
										{ D3DRENDERSTATE_CULLMODE, D3DCULL_NONE },
										{ D3DRENDERSTATE_ZENABLE, fZEnabled },
										{ D3DRENDERSTATE_ZWRITEENABLE, fZWriteEnabled },
										{ D3DRENDERSTATE_ZFUNC, fCurrZCmpFunc },
										{ D3DRENDERSTATE_FILLMODE, D3DFILL_SOLID },
										{ D3DRENDERSTATE_DITHERENABLE, TRUE },
										{ D3DRENDERSTATE_SPECULARENABLE, FALSE },
										{ D3DRENDERSTATE_ANTIALIAS, FALSE },
										{ D3DRENDERSTATE_FOGENABLE, FALSE },
										{ D3DRENDERSTATE_FOGCOLOR, 0 },
										{ 0xffffffff, 0xffffffff },
									};
									for (int i = 0; ; i++)
									{
										unsigned long state = states[i][0];
										unsigned long value = states[i][1];
										if (state == 0xffffffff && value == 0xffffffff)
											break;
										D3D_DEVICE->SetRenderState((D3DRENDERSTATETYPE)state, value);
									}

									field_3c3c = 1;
									if (field_3c42 && !HasZBufferLessHSR(CHOSEN_CAPS))
										field_3c3c = 3;
									vfunction101();
									return 1;
								}
							}
						}
					}
				}
			}
		}
	}

	mDoneD3D();
	return 0;
}

#undef CHOSEN_CAPS
#undef HARDWARE_CAPS
#undef SOFTWARE_CAPS

// FUNCTION: STARFLEETOP 0x0069dcb0
unsigned char tD3DViewMgr::mEnableLuminanceTexturing(unsigned char enable)
{
	unsigned char old = field_8008;
	field_8008 = enable;
	return old;
}

// The stage and state numbers are DirectX 6's, as in mInitD3D.
// FUNCTION: STARFLEETOP 0x0069dcd0
void tD3DViewMgr::mSetupTexture(eMultipassTextures textures) const
{
	switch (textures)
	{
	case 2:
		D3D_DEVICE->SetTextureStageState(0, 2, 2);
		D3D_DEVICE->SetTextureStageState(0, 3, 0);
		D3D_DEVICE->SetTextureStageState(0, 1, 7);
		D3D_DEVICE->SetTextureStageState(0, 5, 2);
		D3D_DEVICE->SetTextureStageState(0, 4, 2);
		D3D_DEVICE->SetTextureStageState(1, 1, 1);
		D3D_DEVICE->SetTextureStageState(1, 4, 1);
		break;
	case 1:
		D3D_DEVICE->SetTextureStageState(0, 2, 2);
		D3D_DEVICE->SetTextureStageState(0, 3, 0);
		D3D_DEVICE->SetTextureStageState(0, 1, 2);
		D3D_DEVICE->SetTextureStageState(0, 5, 2);
		D3D_DEVICE->SetTextureStageState(0, 4, 2);
		D3D_DEVICE->SetTextureStageState(1, 1, 1);
		D3D_DEVICE->SetTextureStageState(1, 4, 1);
		break;
	case 0:
		D3D_DEVICE->SetTextureStageState(0, 2, 2);
		D3D_DEVICE->SetTextureStageState(0, 3, 0);
		D3D_DEVICE->SetTextureStageState(0, 1, 4);
		D3D_DEVICE->SetTextureStageState(0, 5, 2);
		D3D_DEVICE->SetTextureStageState(0, 4, 2);
		D3D_DEVICE->SetTextureStageState(1, 1, 1);
		D3D_DEVICE->SetTextureStageState(1, 4, 1);
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0069ddf0
void tD3DViewMgr::mTestLuminanceTexturing()
{
	if (field_8009)
		return;

	DWORD passes;
	unsigned char alphaTest = mAlphaTestEnable(0);
	unsigned char blend = mBlendEnable(0);
	vfunction54(2);
	if (D3D_DEVICE->ValidateDevice(&passes) == DD_OK)
	{
		mBlendEnable(1);
		vfunction42(1, 4);
		vfunction54(1);
		if (D3D_DEVICE->ValidateDevice(&passes) == DD_OK)
			field_800c |= 1;
	}

	mAlphaTestEnable(1);
	mBlendEnable(0);
	vfunction54(2);
	if (D3D_DEVICE->ValidateDevice(&passes) == DD_OK)
	{
		mBlendEnable(1);
		vfunction42(1, 4);
		vfunction54(1);
		if (D3D_DEVICE->ValidateDevice(&passes) == DD_OK)
			field_800c |= 2;
	}

	mAlphaTestEnable(alphaTest);
	mBlendEnable(blend);
	vfunction54(0);
}

#undef D3D_DEVICE

// FUNCTION: STARFLEETOP 0x0069df50
void tD3DViewMgr::mInitView3D(const tGLRectI *pViewPortRect)
{
	mInitExt();

	tGLRectI bounds;
	bounds.left = 0;
	bounds.top = 0;
	bounds.right = RectWidth(field_3c10.mGetBackBuffer()->mGetBounds());
	bounds.bottom = RectHeight(field_3c10.mGetBackBuffer()->mGetBounds());

	tGLRectI view;
	if (pViewPortRect)
	{
		view.left = pViewPortRect->left > bounds.left ? pViewPortRect->left : bounds.left;
		view.top = pViewPortRect->top > bounds.top ? pViewPortRect->top : bounds.top;
		view.right = bounds.right <= pViewPortRect->right ? bounds.right : pViewPortRect->right;
		view.bottom = bounds.bottom <= pViewPortRect->bottom ? bounds.bottom : pViewPortRect->bottom;
	}
	else
	{
		view = bounds;
	}

	mSetViewport(RectWidth(view), RectHeight(view), view.left, view.top);

	field_3c30 = 0;
	field_3c28 = 1;
	if (--field_3c2c < 0)
		field_3c2c = 0;

	mClear(1, 1);
}
