#include <windows.h>
#include "dmp3d/dx6/d3dframe.h"
#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tD3DViewSurfMgr.h"
#include "unsorted/tGLSurface.h"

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

// FUNCTION: STARFLEETOP 0x0069e670
unsigned char tD3DViewMgr::mIsBlendEnabled()
{
	return field_0x1ed8;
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
