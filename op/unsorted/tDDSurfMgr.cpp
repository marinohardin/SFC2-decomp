#include "dmp3d/glsurface/tDDSurfMgr.h"
#include <d3d.h>
#include "dmp3d/glsurface/tDDSurfMgr_inline.h"

// MATCH-ONLY: in view here, so that the deleting destructor this unit emits with the vtable expands
// it, as the claimed one (0x006b3440) does.
inline void tDDSurfMgr::mDone()
{
	TDDSURFMGR_DONE_BODY
}

// 0x00c7c614: the one manager dmpCreateDDSurfMgr (0x006b4fe0) hands out.
static tDDSurfMgr *gDDSurfMgr;

extern int g_00c7c608;    // the nesting counter of dmp3d/glsurface/tDDSurfMgr.cpp
bool fn_0040135f();

// FUNCTION: STARFLEETOP 0x006b4a50
HRESULT tDDSurfMgr::mSetupPalette()
{
	PALETTEENTRY peColorTable[256];
	int i;

	HDC hdc = GetDC( NULL );
	GetSystemPaletteEntries( hdc, 0, 256, peColorTable );
	ReleaseDC( NULL, hdc );

	if ( fFlag0 )
	{
		for ( i = 1; i < 255; i++ )
			peColorTable[i].peFlags = PC_RESERVED;
		peColorTable[0].peFlags = D3DPAL_READONLY;
		peColorTable[255].peFlags = D3DPAL_READONLY;
	}
	else
	{
		for ( i = 0; i < 10; i++ )
			peColorTable[i].peFlags = D3DPAL_READONLY;
		for ( i = 10; i < 246; i++ )
			peColorTable[i].peFlags = PC_RESERVED;
		for ( i = 246; i < 256; i++ )
			peColorTable[i].peFlags = D3DPAL_READONLY;
	}

	return fDD->CreatePalette( DDPCAPS_8BIT, peColorTable, &m758, NULL );
}

// FUNCTION: STARFLEETOP 0x006b4b10
unsigned char tDDSurfMgr::mPause( unsigned char a1 )
{
	if (!fFlag4)
		return false;

	if (a1)
	{
		if (++m75c == 1)
		{
			if (fFlag3 && fDD)
				fDD->FlipToGDISurface();
			if (fHWnd)
				InvalidateRect(fHWnd, NULL, FALSE);
		}
	}
	else
	{
		if (--m75c < 0)
		{
			m75c = 0;
			return false;
		}
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x006b4b90
LRESULT CALLBACK tDDSurfMgr::mWndProcStub( HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam )
{
	if (!fMaster)
		return DefWindowProc(hwnd, msg, wParam, lParam);

	return fMaster->fn_006b4be0(hwnd, msg, wParam, lParam);
}

// FUNCTION: STARFLEETOP 0x006b4be0
LRESULT __stdcall tDDSurfMgr::fn_006b4be0( HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam )
{
	if (g_00c7c608 && msg == WM_WINDOWPOSCHANGING)
		((WINDOWPOS *)lParam)->flags |= SWP_NOSIZE | SWP_NOMOVE;

	if (!fFlag4)
	{
		if (!fOldWndProc)
			return DefWindowProc(hwnd, msg, wParam, lParam);
		return CallWindowProc(fOldWndProc, hwnd, msg, wParam, lParam);
	}

	if (!fOldWndProc)
		return DefWindowProc(hwnd, msg, wParam, lParam);

	switch (msg)
	{
	case WM_MOVE:
		{
			POINT pt = { 0, 0 };
			ClientToScreen(hwnd, &pt);
			int dx = pt.x - m748.left;
			int dy = pt.y - m748.top;
			m748.left += dx;
			m748.top += dy;
			m748.right += dx;
			m748.bottom += dy;
		}
		break;

	case WM_ACTIVATE:
		{
			WORD active = LOWORD(wParam);
			int minimized = HIWORD(wParam);
			if (active == WA_INACTIVE && fn_0040135f())
				mPause(1);
			else if (!minimized && fn_0040135f())
				mPause(0);
		}
		break;

	case WM_ENTERMENULOOP:
		mPause(1);
		if (m75c == 1)
		{
			DrawMenuBar(hwnd);
			RedrawWindow(hwnd, NULL, NULL, RDW_FRAME);
		}
		break;

	case WM_EXITMENULOOP:
		mPause(0);
		break;

	case WM_SETCURSOR:
		if (fFlag3 && !m75c)
		{
			SetCursor(NULL);
			return 1;
		}
		break;

	case WM_PAINT:
		if (m75c)
		{
			char text[] = "Paused";
			PAINTSTRUCT ps;
			RECT rect;
			SIZE size;

			HDC hdc = BeginPaint(hwnd, &ps);
			GetClientRect(hwnd, &rect);
			PatBlt(hdc, 0, 0, rect.right - rect.left, rect.bottom - rect.top, BLACKNESS);
			int oldMode = SetBkMode(hdc, TRANSPARENT);
			COLORREF oldColor = SetTextColor(hdc, RGB(255, 255, 255));
			int len = strlen(text);
			GetTextExtentPoint32(hdc, text, len, &size);
			TextOut(hdc, (rect.right - size.cx) / 2, (rect.bottom - size.cy) / 2, text, len);
			SetTextColor(hdc, oldColor);
			SetBkMode(hdc, oldMode);
			EndPaint(hwnd, &ps);
			return 1;
		}
		break;

	case WM_GETMINMAXINFO:
		{
			MINMAXINFO *info = (MINMAXINFO *)lParam;
			info->ptMaxSize.x = m760;
			info->ptMaxSize.y = m764;
			info->ptMaxPosition.x = 0;
			info->ptMaxPosition.y = 0;
			info->ptMaxTrackSize.x = m760;
			info->ptMaxTrackSize.y = m764;
			info->ptMinTrackSize.x = m760;
			info->ptMinTrackSize.y = m764;
		}
		return 0;

	case WM_NCPAINT:
		if (fFlag0 && !m75c)
			return 0;
		break;

	case WM_MOVING:
		if (fFlag0)
		{
			GetWindowRect(hwnd, (LPRECT)lParam);
			return 1;
		}
		break;
	}

	return CallWindowProc(fOldWndProc, hwnd, msg, wParam, lParam);
}

// FUNCTION: STARFLEETOP 0x006b4fc0
void tDDSurfMgr::mTrueRelease()
{
	delete this;
	gDDSurfMgr = NULL;
}

// FUNCTION: STARFLEETOP 0x006b4fe0
tGLSurfMgr *dmpCreateDDSurfMgr()
{
	if (!gDDSurfMgr)
		gDDSurfMgr = new tDDSurfMgr;
	if (gDDSurfMgr)
		gDDSurfMgr->mAddRef();
	return (tGLSurfMgr *)gDDSurfMgr;
}

// FUNCTION: STARFLEETOP 0x006b5040
tGLSurface *tDDSurfMgr::mGetFrontBuffer()
{
	return (tGLSurface *)m620;
}

// FUNCTION: STARFLEETOP 0x006b5050
tGLSurface *tDDSurfMgr::mGetBackBuffer()
{
	return (tGLSurface *)m6a4;
}
