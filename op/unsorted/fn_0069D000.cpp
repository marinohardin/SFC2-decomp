#include <windows.h>
#include <string.h>
#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"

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
