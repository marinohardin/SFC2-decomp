// Unit:      unsorted/tD3DViewMgr_0069E040.cpp
// Functions: 0x0069e040 to 0x0069e040, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define STRICT
#include <windows.h>
#include "dmp3d/dx6/d3dframe.h"
#include "dmp3d/d3d/tD3DViewMgr.h"

// FUNCTION: STARFLEETOP 0x0069e040
void tD3DViewMgr::mDoneD3D()
{
	if (fHWnd && field_8004)
	{
		field_8004->SetCooperativeLevel(fHWnd, DDSCL_NORMAL);
		field_8004->Release();
		field_8004 = 0;
	}
	if (fHWnd && field_3c40)
	{
		field_3c40 = 0;
		SetWindowPos(fHWnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOOWNERZORDER);
	}
	if (fHWnd && fOldWndProc && IsWindow(fHWnd))
		SetWindowLong(fHWnd, GWL_WNDPROC, (LONG)fOldWndProc);
	fOldWndProc = 0;
	fHWnd = 0;

	field_3c10.mDone();
	mDoneTextures();

	if (field_3c54)
	{
		field_3c54->DestroyObjects();
		delete field_3c54;
		field_3c54 = 0;
	}
	field_7f64 = 0;
	field_3c41 = 0;
	field_3c42 = 0;
	field_1f4c.field_1cc0 = 0;
}
