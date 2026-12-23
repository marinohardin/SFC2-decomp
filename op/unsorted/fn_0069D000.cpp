#include <windows.h>
#include <string.h>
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

// HYPOTHESIS: +0xc holds the DirectDraw interface the view gives the manager. The class derives
// from tGLSurfMgr, which its header does not declare as the base yet, hence the cast.
// FUNCTION: STARFLEETOP 0x0069d080
tGLSurface *tD3DViewSurfMgr::mCreateSurface(const tGLPixFmt &pixFmt, unsigned int width, unsigned int height, unsigned char bMakeNative)
{
	if (!bMakeNative)
		return ((tGLSurfMgr *)this)->tGLSurfMgr::mCreateSurface(pixFmt, width, height, 0);

	if (width == 0)
	{
		field_0x4 = 8;
		return 0;
	}
	if (height == 0)
	{
		field_0x4 = 9;
		return 0;
	}
	if (!PixFmtIsValid(pixFmt))
	{
		field_0x4 = 7;
		return 0;
	}

	field_0x4 = 7;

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

		if (((LPDIRECTDRAW)field_0xc)->CreateSurface((LPDDSURFACEDESC)&ddsd, &surface, NULL) == DD_OK)
		{
			memset(&ddsd, 0, sizeof(ddsd));
			ddsd.dwSize = sizeof(ddsd);
			if (surface->GetSurfaceDesc((LPDDSURFACEDESC)&ddsd) != DD_OK)
			{
				surface->Release();
				field_0x4 = 7;
				return 0;
			}

			tDDSurface *ddSurface = new tDDSurface;
			if (!ddSurface)
			{
				surface->Release();
				field_0x4 = 4;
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
