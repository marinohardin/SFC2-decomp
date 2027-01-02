#include <windows.h>
#include "dmp3d/dx6/d3dframe.h"
#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tD3DViewSurfMgr.h"
#include "unsorted/tGLSurface.h"

extern unsigned long fCurrZCmpFunc;    // 0x00884134, defined in unsorted/fn_0069D000.cpp
extern unsigned long fZEnabled;    // 0x00884138, defined in unsorted/fn_0069D000.cpp
extern unsigned long fZWriteEnabled;    // 0x0088413c, likewise

// FUNCTION: STARFLEETOP 0x0069e150
unsigned char tD3DViewMgr::mEnumDispModes(fn_0069f510_Callback, void *)
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069e160
unsigned char tD3DViewMgr::mInitFullscreen(void *window, void *, int width, int height,
	const tGLRectI *rect, unsigned char flags)
{
	_GUID *driver, *device;
	_DDSURFACEDESC2 *mode;
	mDone();
	ShowWindow((HWND)window, SW_HIDE);
	unsigned char chosen = mChooseFullscreen((HWND__ *)window, &driver, &device, &mode, width, height, 16);
	ShowWindow((HWND)window, SW_RESTORE);
	if (!chosen)
		return 0;
	if (!mInitD3D((HWND__ *)window, driver, device, mode, 0, flags))
		return 0;
	mInitView3D(rect);
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069e200
unsigned char tD3DViewMgr::mInitWindowed(void *window, void *, const tGLRectI *rect, unsigned char flags)
{
	_GUID *driver, *device;
	mDone();
	if (!mChooseWindowed((HWND__ *)window, &driver, &device))
		return 0;
	if (!mInitD3D((HWND__ *)window, driver, device, 0, 1, flags))
		return 0;
	mInitView3D(rect);
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069e270
unsigned char tD3DViewMgr::mDone()
{
	field_3c28 = 0;
	mDoneTextures();
	mDoneD3D();
	tView3DExt::mDone();
	mResetDataMembers();
	return 1;
}

// HYPOTHESIS: a counter bumped by the 3D view manager; type taken from the add.
extern long g_00c7c0b0;

// FUNCTION: STARFLEETOP 0x0069e2a0
void fn_0069e2a0()
{
	g_00c7c0b0++;
}

// FUNCTION: STARFLEETOP 0x0069e2b0
void *tD3DViewMgr::mDispose()
{
	if (--g_00c7c0b0 < 0)
	{
		g_00c7c0b0 = 0;
		return 0;
	}
	if (g_00c7c0b0 == 0 && fTheMgr)
	{
		fTheMgr->mDone();
		delete fTheMgr;
		fTheMgr = 0;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069e300
unsigned char tD3DViewMgr::mBeginScene()
{
	if (!field_3c28)
		return 0;
	if (field_3c2c)
		return 0;
	if (++field_3c30 != 1)
	{
		field_3c30--;
		return 0;
	}
	if (field_0x1edc)
		field_0x1edc(field_3c10.mGetBackBuffer(), field_0x1ee0);
	for (int i = 0; i < 2; i++)
	{
		long result = field_7f64->vtbl->BeginScene(field_7f64);
		if (result == 0)
			return 1;
		bool restored = true;
		if (result == DDERR_SURFACELOST && field_3c54)
		{
			restored &= mRestoreTextures();
			restored &= field_3c54->RestoreSurfaces() == 0;
		}
		if (!restored)
			break;
	}
	field_3c30--;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069e3d0
unsigned char tD3DViewMgr::mEndScene()
{
	if (!field_3c28)
		return 0;
	if (--field_3c30 != 0)
	{
		field_3c30++;
		return 0;
	}
	tD3DBatch *sub = &field_1f4c;
	if (sub->field_1cb0 != 0)
		sub->mRealFlush();
	for (int i = 0; i < 2; i++)
	{
		long result = field_7f64->vtbl->EndScene(field_7f64);
		if (result == 0)
		{
			if (field_0x1ee4)
				field_0x1ee4(field_3c10.mGetBackBuffer(), field_0x1ee8);
			return 1;
		}
		bool restored = true;
		if (result == DDERR_SURFACELOST && field_3c54)
		{
			restored &= mRestoreTextures();
			restored &= field_3c54->RestoreSurfaces() == 0;
		}
		if (!restored)
			return 0;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069e490
unsigned int tD3DViewMgr::mSetPolygonMode(unsigned int mode)
{
	int value;
	switch (mode)
	{
	case 8:
		value = 1;
		break;
	case 9:
		value = 2;
		break;
	case 10:
		value = 3;
		break;
	default:
		return field_3c34;
	}
	tD3DBatch *sub = &field_1f4c;
	if (sub->field_1cb0 != 0)
		sub->mRealFlush();
	unsigned int old = field_3c34;
	if (field_7f64->vtbl->SetState(field_7f64, 8, value) == 0)
		field_3c34 = mode;
	return old;
}

// FUNCTION: STARFLEETOP 0x0069e510
unsigned int tD3DViewMgr::mGetPolygonMode()
{
	return field_3c34;
}

// FUNCTION: STARFLEETOP 0x0069e520
unsigned char tD3DViewMgr::mSetClearColor(unsigned char red, unsigned char green, unsigned char blue)
{
	if (!field_3c28)
		return 0;
	if (field_3c2c)
		return 0;
	if (field_3c30 > 0)
		return 0;
	field_3c38 = RGBA_MAKE(red, green, blue, 0xff);
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069e590
unsigned char tD3DViewMgr::mEnableGlobalBlend(unsigned char enable)
{
	unsigned char old = field_0x1ed8;
	if (!field_3c28 || field_3c2c || field_3c30 <= 0)
		return old;
	bool value = enable != 0;
	if (field_0x1ed8 != value)
	{
		tD3DBatch *sub = &field_1f4c;
		field_0x1ed8 = value;
		if (sub->field_1cb0 != 0)
			sub->mRealFlush();
		int destBlend;
		if (value)
		{
			field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
			destBlend = D3DBLEND_ONE;
		}
		else
		{
			field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
			destBlend = D3DBLEND_ZERO;
		}
		if (field_3f4c != D3DBLEND_ONE)
		{
			field_3f4c = D3DBLEND_ONE;
			field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
		}
		if (destBlend != field_3f50)
		{
			field_3f50 = destBlend;
			field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_DESTBLEND, destBlend);
		}
	}
	return old;
}

// FUNCTION: STARFLEETOP 0x0069e670
unsigned char tD3DViewMgr::mIsBlendEnabled()
{
	return field_0x1ed8;
}

// FUNCTION: STARFLEETOP 0x0069e680
unsigned char tD3DViewMgr::mBlendEnable(unsigned char enable)
{
	unsigned char old = field_0x1ed8;
	if (!field_3c28 || field_3c2c || field_3c30 <= 0)
		return old;
	bool value = enable != 0;
	if (field_0x1ed8 != value)
	{
		tD3DBatch *sub = &field_1f4c;
		if (sub->field_1cb0 != 0)
			sub->mRealFlush();
		field_0x1ed8 = value;
		field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ALPHABLENDENABLE, value);
	}
	return old;
}

// MATCH-ONLY: in 0x0069e700 both defaults go to the last return 0; with a return of their own the
// compiler places a copy of the exit after each switch.
// FUNCTION: STARFLEETOP 0x0069e700
unsigned char tD3DViewMgr::mBlendFunc(eBlendFactor srcFactor, eBlendFactor destFactor)
{
	int srcBlend, destBlend;
	switch (srcFactor)
	{
	case 0x1:
		srcBlend = D3DBLEND_ZERO;
		break;
	case 0x2:
		srcBlend = D3DBLEND_ONE;
		break;
	case 0x4:
		srcBlend = D3DBLEND_SRCCOLOR;
		break;
	case 0x8:
		srcBlend = D3DBLEND_INVSRCCOLOR;
		break;
	case 0x10:
		srcBlend = D3DBLEND_DESTCOLOR;
		break;
	case 0x20:
		srcBlend = D3DBLEND_INVDESTCOLOR;
		break;
	case 0x40:
		srcBlend = D3DBLEND_SRCALPHA;
		break;
	case 0x80:
		srcBlend = D3DBLEND_INVSRCALPHA;
		break;
	case 0x100:
		srcBlend = D3DBLEND_DESTALPHA;
		break;
	case 0x200:
		srcBlend = D3DBLEND_INVDESTALPHA;
		break;
	case 0x400:
		srcBlend = D3DBLEND_SRCALPHASAT;
		break;
	default:
		goto fail;
	}
	switch (destFactor)
	{
	case 0x1:
		destBlend = D3DBLEND_ZERO;
		break;
	case 0x2:
		destBlend = D3DBLEND_ONE;
		break;
	case 0x4:
		destBlend = D3DBLEND_SRCCOLOR;
		break;
	case 0x8:
		destBlend = D3DBLEND_INVSRCCOLOR;
		break;
	case 0x10:
		destBlend = D3DBLEND_DESTCOLOR;
		break;
	case 0x20:
		destBlend = D3DBLEND_INVDESTCOLOR;
		break;
	case 0x40:
		destBlend = D3DBLEND_SRCALPHA;
		break;
	case 0x80:
		destBlend = D3DBLEND_INVSRCALPHA;
		break;
	case 0x100:
		destBlend = D3DBLEND_DESTALPHA;
		break;
	case 0x200:
		destBlend = D3DBLEND_INVDESTALPHA;
		break;
	case 0x400:
		destBlend = D3DBLEND_SRCALPHASAT;
		break;
	default:
		goto fail;
	}
	if (!field_3c28)
		return 0;
	if (field_3c2c)
		return 0;
	if (field_3c30 <= 0)
		return 0;
	if (srcBlend != field_3f4c || destBlend != field_3f50)
	{
		tD3DBatch *sub;
		sub = &field_1f4c;
		if (sub->field_1cb0 != 0)
			sub->mRealFlush();
		if (srcBlend != field_3f4c)
		{
			field_3f4c = srcBlend;
			if (field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_SRCBLEND, srcBlend) != 0)
				return 0;
		}
		if (destBlend != field_3f50)
		{
			field_3f50 = destBlend;
			if (field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_DESTBLEND, destBlend) != 0)
			{
fail:
				return 0;
			}
		}
	}
	return 1;
}

unsigned long fn_0069e950(unsigned long flags);

// FUNCTION: STARFLEETOP 0x0069e940
unsigned long tD3DViewMgr::mGetSrcBlendCaps()
{
	return fn_0069e950(((D3DDEVICEDESC *)field_3c58)->dpcTriCaps.dwSrcBlendCaps);
}

// FUNCTION: STARFLEETOP 0x0069e950
unsigned long fn_0069e950(unsigned long flags)
{
	unsigned long result = 0;
	if (flags & 0x1)
		result = 0x1;
	if (flags & 0x2)
		result |= 0x2;
	if (flags & 0x4)
		result |= 0x4;
	if (flags & 0x8)
		result |= 0x8;
	if (flags & 0x100)
		result |= 0x10;
	if (flags & 0x200)
		result |= 0x20;
	if (flags & 0x10)
		result |= 0x40;
	if (flags & 0x20)
		result |= 0x80;
	if (flags & 0x40)
		result |= 0x100;
	if (flags & 0x80)
		result |= 0x200;
	if (flags & 0x400)
		result |= 0x400;
	return result;
}

// FUNCTION: STARFLEETOP 0x0069e9b0
unsigned long tD3DViewMgr::mGetDstBlendCaps()
{
	return fn_0069e950(((D3DDEVICEDESC *)field_3c58)->dpcTriCaps.dwDestBlendCaps);
}

// FUNCTION: STARFLEETOP 0x0069e9c0
unsigned char tD3DViewMgr::mAlphaTestEnable(unsigned char enable)
{
	unsigned char old = field_3f54;
	if (!field_3c28 || field_3c2c || field_3c30 <= 0)
		return old;
	int func;
	unsigned long caps = ((D3DDEVICEDESC *)field_3c58)->dpcTriCaps.dwAlphaCmpCaps;
	if (caps & D3DPCMPCAPS_GREATER)
		func = D3DCMP_GREATER;
	else if (caps & D3DPCMPCAPS_GREATEREQUAL)
		func = D3DCMP_GREATEREQUAL;
	else
		return old;
	if (old != enable)
	{
		tD3DBatch *sub = &field_1f4c;
		if (sub->field_1cb0 != 0)
			sub->mRealFlush();
		field_3f54 = enable != 0;
		if (enable)
		{
			field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ALPHATESTENABLE, TRUE);
			field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ALPHAREF, 8);
			field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ALPHAFUNC, func);
		}
		else
		{
			field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ALPHATESTENABLE, FALSE);
		}
	}
	return old;
}

// FUNCTION: STARFLEETOP 0x0069eaa0
unsigned char tD3DViewMgr::mClear(int left, int top, int right, int bottom, unsigned char clearColor, unsigned char clearZ)
{
	if (!field_3c28)
		return 0;
	if (field_3c2c)
		return 0;
	if (field_3c30 > 0)
		return 0;
	unsigned long flags = (clearColor ? D3DCLEAR_TARGET : 0) | (clearZ ? D3DCLEAR_ZBUFFER : 0);
	flags &= field_3c3c;
	if (flags)
	{
		int x = (int)field_0x75c;
		int y = (int)field_0x760;
		D3DRECT rect;
		rect.x1 = x + left;
		rect.y1 = y + top;
		rect.x2 = x + right;
		rect.y2 = y + bottom;
		return field_3c54->GetViewport()->Clear2(1, &rect, flags, field_3c38, 1.0f, 0) == 0;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069eb90
unsigned char tD3DViewMgr::mFlip()
{
	if (!field_3c28)
		return 0;
	if (field_3c2c)
		return 0;
	if (field_3c30 > 0)
		return 0;
	if (IsIconic(fHWnd))
		return 0;
	bool shown = field_3c54->ShowFrame() == 0;
	return shown;
}

// FUNCTION: STARFLEETOP 0x0069ebf0
unsigned char tD3DViewMgr::mEnableZWriteAndTest(unsigned char enable)
{
	enable = enable != 0;
	if (enable != fZEnabled)
	{
		fZEnabled = enable;
		tD3DBatch *sub = &field_1f4c;
		if (sub->field_1cb0 != 0)
			sub->mRealFlush();
		field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ZENABLE, enable);
		fZWriteEnabled = enable;
		field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ZWRITEENABLE, enable);
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069ec60
unsigned char tD3DViewMgr::mEnableZWrite(unsigned char enable)
{
	enable = enable != 0;
	if (enable != fZWriteEnabled)
	{
		fZWriteEnabled = enable;
		tD3DBatch *sub = &field_1f4c;
		if (sub->field_1cb0 != 0)
			sub->mRealFlush();
		field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ZWRITEENABLE, fZWriteEnabled);
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069ecc0
unsigned char tD3DViewMgr::mEnableZTest(unsigned char enable)
{
	unsigned long func = enable ? D3DCMP_LESSEQUAL : D3DCMP_ALWAYS;
	if (fCurrZCmpFunc != func)
	{
		tD3DBatch *sub = &field_1f4c;
		fCurrZCmpFunc = func;
		if (sub->field_1cb0 != 0)
			sub->mRealFlush();
		field_7f64->vtbl->SetState(field_7f64, D3DRENDERSTATE_ZFUNC, func);
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069ed10
long __stdcall tD3DViewMgr::mWndProcStub(HWND__ *hwnd, unsigned int msg, unsigned int wParam, long lParam)
{
	if (!fTheMgr)
		return DefWindowProc(hwnd, msg, wParam, lParam);
	return fTheMgr->mWndProc(hwnd, msg, wParam, lParam);
}

// The messages mWndProc (0x0069ed60) handles itself; field_3c2c counts the open menu loops.
// HYPOTHESIS: an inline helper, its name this project's own. With the switch written in mWndProc
// the compiler saves the registers on entry; the original saves them after the early returns.
inline long tD3DViewMgr::InlineHandleMessage(HWND__ *hwnd, unsigned int msg, unsigned int wParam, long lParam)
{
	switch (msg)
	{
	case WM_MOVE:
		if (field_3c41 && field_3c54)
			field_3c54->Move((short)LOWORD(lParam), (short)HIWORD(lParam));
		break;
	case WM_ACTIVATE:
		if (!field_3c41)
		{
			if (LOWORD(wParam) == WA_INACTIVE || HIWORD(wParam))
				field_3c54->FlipToGDISurface(TRUE);
		}
		break;
	case WM_GETMINMAXINFO:
		{
			MINMAXINFO *info = (MINMAXINFO *)lParam;
			int width = field_3c44[2] - field_3c44[0];
			int height = field_3c44[3] - field_3c44[1];
			info->ptMaxTrackSize.x = width;
			info->ptMaxTrackSize.y = height;
			info->ptMinTrackSize.x = width;
			info->ptMinTrackSize.y = height;
			return 0;
		}
	case WM_PAINT:
		if (field_3c2c && !field_3c41)
			field_3c54->FlipToGDISurface(TRUE);
		break;
	case WM_SETCURSOR:
		if (!field_3c2c && !field_3c41)
		{
			SetCursor(0);
			return 1;
		}
		break;
	case WM_NCPAINT:
		if (!field_3c2c && !field_3c41)
			return 0;
		break;
	case WM_SYSCOMMAND:
		if (LOWORD(wParam) == SC_MONITORPOWER)
			return 1;
		break;
	case WM_ENTERMENULOOP:
		if (++field_3c2c == 1 && !field_3c41)
			field_3c54->FlipToGDISurface(TRUE);
		break;
	case WM_EXITMENULOOP:
		if (--field_3c2c < 0)
			field_3c2c = 0;
		break;
	case WM_MOVING:
		if (!field_3c41)
		{
			GetWindowRect(hwnd, (RECT *)lParam);
			return 1;
		}
		break;
	}
	return CallWindowProc(fOldWndProc, hwnd, msg, wParam, lParam);
}

// FUNCTION: STARFLEETOP 0x0069ed60
long __stdcall tD3DViewMgr::mWndProc(HWND__ *hwnd, unsigned int msg, unsigned int wParam, long lParam)
{
	if (!field_3c28)
	{
		if (!fOldWndProc)
			return DefWindowProc(hwnd, msg, wParam, lParam);
		return CallWindowProc(fOldWndProc, hwnd, msg, wParam, lParam);
	}
	if (!fOldWndProc)
		return DefWindowProc(hwnd, msg, wParam, lParam);
	return InlineHandleMessage(hwnd, msg, wParam, lParam);
}

// The three constructors the original expands in 0x0069f020.
inline tD3DViewMgr::tD3DBatch::tD3DBatch()
{
	field_1cb0 = 0;
	field_1cb4 = 0;
	field_1cb8 = field_0000;
	field_1cbc = -1;
	field_1cc0 = 0;
}

inline tD3DViewSurfMgr::tD3DViewSurfMgr()
{
	field_0014 = 0;
	field_0010 = 0;
}

inline tD3DViewMgr::tD3DViewMgr()
{
	mResetDataMembers();
}

VOID GetDXVersion( DWORD* pdwDXVersion, DWORD* pdwDXPlatform );    // dmp3d/dx6/getdxver.cpp

// FUNCTION: STARFLEETOP 0x0069f020
tView3D *dmpGetD3DView3D()
{
	DWORD version, platform;
	GetDXVersion(&version, &platform);
	if (version < 0x600)
	{
		MessageBox(0, "This program requires at least DirectX version 6.", "Error", MB_ICONHAND);
		return 0;
	}
	if (!tD3DViewMgr::fTheMgr)
		tD3DViewMgr::fTheMgr = new tD3DViewMgr;
	if (tD3DViewMgr::fTheMgr)
		tD3DViewMgr::fTheMgr->vfunction7();
	return tD3DViewMgr::fTheMgr;
}

// HYPOTHESIS: a global matrix; its name is not known.
// FUNCTION: STARFLEETOP 0x0069f140
tMatrix g_00c7c068;

// FUNCTION: STARFLEETOP 0x0069f160
void tGLSurfMgr::mTrueRelease()
{
	delete this;
}

// FUNCTION: STARFLEETOP 0x0069f170
int tGLSurfMgr::mAddRef()
{
	return ++field_0008;
}

// FUNCTION: STARFLEETOP 0x0069f180
tGLSurfMgr *tGLSurfMgr::mDispose()
{
	mRelease();
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069f1a0
unsigned char tD3DViewSurfMgr::mEnumDispModes(unsigned char (*)(int, int, int, void *), void *)
{
	field_0004 = 6;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069f1b0
unsigned char tD3DViewSurfMgr::mInitFullScreenBitBlt(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void *, void *)
{
	field_0004 = 6;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069f1c0
unsigned char tD3DViewSurfMgr::mInitWindowed(unsigned int, unsigned int, unsigned int, void *, void *)
{
	field_0004 = 6;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069f1d0
void tD3DViewSurfMgr::mDone()
{
	field_000c = 0;
	if (field_0010 != 0)
	{
		field_0010->mRelease();
		field_0010 = 0;
	}
	if (field_0014 != 0)
	{
		field_0014->mRelease();
		field_0014 = 0;
	}
	tGLSurfMgr::mDone();
}

// The linker shares this body with tSequencePart::mGetSeed, the symbol table's name for it.
// FUNCTION: STARFLEETOP 0x0069f210
tGLSurface *tD3DViewSurfMgr::mGetFrontBuffer()
{
	return field_0010;
}

// FUNCTION: STARFLEETOP 0x0069f220
unsigned char tD3DViewSurfMgr::mSwapBuffers(unsigned char)
{
	field_0004 = 6;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069f230
unsigned char tD3DViewSurfMgr::mCopyToFront(const tGLRectI &, const tGLRectI &, tGLSurface *, unsigned char)
{
	field_0004 = 6;
	return 0;
}

// The linker shares this body with mIsCopyComplete.
// FUNCTION: STARFLEETOP 0x0069f240
unsigned char tD3DViewSurfMgr::mIsSwapComplete()
{
	field_0004 = 6;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069f250
tGLSurfMgr *tD3DViewMgr::mGetSurfMgr()
{
	return &field_3c10;
}

// FUNCTION: STARFLEETOP 0x0069f260
unsigned char tD3DViewMgr::mSinglePassMultiTexturing() const
{
	return field_8009;
}

// FUNCTION: STARFLEETOP 0x0069f270
unsigned long tD3DViewMgr::mGetTexturingCaps() const
{
	return field_800c;
}

// FUNCTION: STARFLEETOP 0x0069f280
// FUNCTION: STARFLEETOP 0x0069f2a0
tD3DViewMgr::~tD3DViewMgr()
{
	// mDone()'s body (0x0069e270), which the original inlined here.
	field_3c28 = 0;
	mDoneTextures();
	mDoneD3D();
	tView3DExt::mDone();
	mResetDataMembers();
}

// Inline: the original expands it in ~tD3DViewMgr, for field_3c10.
// FUNCTION: STARFLEETOP 0x0069f350
inline tD3DViewSurfMgr::~tD3DViewSurfMgr()
{
	field_000c = 0;
	if (field_0010 != 0)
	{
		field_0010->mRelease();
		field_0010 = 0;
	}
	if (field_0014 != 0)
	{
		field_0014->mRelease();
		field_0014 = 0;
	}
	tGLSurfMgr::mDone();
}
