// Unit:      unsorted/tMouseMgr_Ex_006A42C0.cpp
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

// HYPOTHESIS: inline helpers too: mEraseOldSaveNew reads the kept rectangle through a pointer for
// these and as members of the manager elsewhere.
static inline void InlineSetSize(tGLRectI &rect, int width, int height)
{
	rect.left = 0;
	rect.top = 0;
	rect.right = width < 0 ? 0 : width;
	rect.bottom = height < 0 ? 0 : height;
}

static inline int InlineWidth(const tGLRectI &rect)
{
	return rect.right - rect.left;
}

static inline int InlineHeight(const tGLRectI &rect)
{
	return rect.bottom - rect.top;
}

static inline void InlineIntersect(tGLRectI &out, const tGLRectI &a, const tGLRectI &b)
{
	out.left = a.left < b.left ? b.left : a.left;
	out.top = a.top < b.top ? b.top : a.top;
	out.right = a.right > b.right ? b.right : a.right;
	out.bottom = a.bottom > b.bottom ? b.bottom : a.bottom;
}

// Puts back what the cursor covered at its old place and keeps what it covers at rect. When the
// two places overlap, only the uncovered strips go to the surface, m_80 gets a copy of the new
// background for the caller to draw on, and *overlap is set.
// FUNCTION: STARFLEETOP 0x006a43b0
unsigned char tMouseMgr_Ex::mEraseOldSaveNew(const tGLRectI &rect, unsigned char *overlap)
{
	*overlap = 0;
	if (!InlineIsEmpty(*(tGLRectI *)&m_58))
	{
		tGLRectI r;
		InlineIntersect(r, *(tGLRectI *)&m_58, rect);
		if (!InlineIsEmpty(r))
		{
			tGLRectI strips[4];
			int count = 0;
			if (r.top > m_5c)
			{
				tGLRectI &strip = strips[count++];
				strip.top = m_5c;
				strip.bottom = r.top;
				strip.left = m_58;
				strip.right = m_60;
			}
			if (r.left > m_58)
			{
				tGLRectI &strip = strips[count++];
				strip.left = m_58;
				strip.right = r.left;
				strip.top = r.top;
				strip.bottom = r.bottom;
			}
			if (r.right < m_60)
			{
				tGLRectI &strip = strips[count++];
				strip.left = r.right;
				strip.right = m_60;
				strip.top = r.top;
				strip.bottom = r.bottom;
			}
			if (r.bottom < m_64)
			{
				tGLRectI &strip = strips[count++];
				strip.top = r.bottom;
				strip.bottom = m_64;
				strip.left = m_58;
				strip.right = m_60;
			}

			if (count == 0)
			{
				tGLRectI image;
				InlineSetSize(image, InlineWidth(*(tGLRectI *)&m_58), InlineHeight(*(tGLRectI *)&m_58));
				mCopyImage(image, m_80, m_7c, 0, 0, 0, 0);
			}
			else
			{
				for (int i = 0; i < count; i++)
					mCopyImage(strips[i], m_10, m_7c, strips[i].left - m_58, strips[i].top - m_5c, 1, m_88);

				tGLSurface *old = m_80;
				m_80 = m_7c;
				m_7c = old;
				int x = r.left - m_58;
				int y = r.top - m_5c;
				if (mSaveMouseImage(rect, m_10))
				{
					tGLRectI image;
					image.left = r.left - rect.left;
					image.top = r.top - rect.top;
					image.right = r.right - rect.left;
					image.bottom = r.bottom - rect.top;
					mCopyImage(image, m_7c, m_80, x, y, 0, 0);
					InlineSetSize(image, InlineWidth(*(tGLRectI *)&m_58), InlineHeight(*(tGLRectI *)&m_58));
					mCopyImage(image, m_80, m_7c, 0, 0, 0, 0);
				}
				else
					return 0;
			}
			*overlap = 1;
			return 1;
		}
		mCopyImage(*(tGLRectI *)&m_58, m_10, m_7c, 0, 0, 0, 0);
	}
	return mSaveMouseImage(rect, m_10);
}
