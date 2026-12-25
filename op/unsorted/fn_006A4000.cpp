// Unit:      unsorted/fn_006A4000.cpp
// Functions: 0x006a42c0 to 0x006a43b0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tMouseMgr_Ex.h"

// HYPOTHESIS: an inline helper of the rectangle, as in unsorted/fn_006A2EC0.cpp.
static inline bool InlineIsEmpty(const tGLRectI &rect)
{
	return rect.left >= rect.right || rect.top >= rect.bottom;
}

// Keeps what surface shows inside rect in m_7c, and rect itself at +0x58.
// FUNCTION: STARFLEETOP 0x006a42c0
unsigned char tMouseMgr_Ex::mSaveMouseImage(const tGLRectI &rect, tGLSurface *surface)
{
	tGLRectI &saved = *(tGLRectI *)&m_58;
	saved = rect;

	const tGLRectI &bounds = surface->mGetBounds();
	tGLRectI r;
	r.left = rect.left < bounds.left ? bounds.left : rect.left;
	r.top = rect.top < bounds.top ? bounds.top : rect.top;
	r.right = rect.right > bounds.right ? bounds.right : rect.right;
	r.bottom = rect.bottom > bounds.bottom ? bounds.bottom : rect.bottom;
	if (!InlineIsEmpty(r))
	{
		tGLRectI image;
		image.left = r.left - rect.left;
		image.top = r.top - rect.top;
		image.right = r.right - rect.left;
		image.bottom = r.bottom - rect.top;
		if (!mCopyImage(image, m_7c, surface, r.left, r.top, 0, 0))
		{
			saved.left = 0;
			saved.top = 0;
			saved.right = 0;
			saved.bottom = 0;
			return 0;
		}
	}
	return 1;
}
