// Unit:      unsorted/tMouseMgr_Ex.cpp
// Functions: 0x006a3140 to 0x006a4140, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "Tiger/tclock.h"
#include "unsorted/tDMPEvt.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tGLSurfMgr.h"
#include "unsorted/tMouseMgr_Ex.h"

// HYPOTHESIS: an inline helper of the rectangle, as in unsorted/fn_006A2EC0.cpp.
static inline bool InlineIsEmpty(const tGLRectI &rect)
{
	return rect.left >= rect.right || rect.top >= rect.bottom;
}

// HYPOTHESIS: an inline helper too: mUpdateMouse subtracts the height, then the width, and only
// then clamps them, as arguments evaluated from the right would be.
static inline void InlineSetSize(tGLRectI &rect, int width, int height)
{
	rect.left = 0;
	rect.top = 0;
	rect.right = width < 0 ? 0 : width;
	rect.bottom = height < 0 ? 0 : height;
}

// FUNCTION: STARFLEETOP 0x006a3140
unsigned char tMouseMgr_Ex::mInit(void *a, void *b, tGLSurfMgr *surfMgr, unsigned char useTimer, unsigned char videoMemory)
{
	mDone();

	tGLSurface *front = surfMgr->mGetFrontBuffer();
	tGLSurface *back = surfMgr->mGetBackBuffer();
	if (front && back)
	{
		tGLRectI &bounds = *(tGLRectI *)&m_48;
		bounds = back->mGetBounds();
		if (!InlineIsEmpty(bounds))
		{
			const tGLPixFmt &format = front->mGetPixFmt();
			m_8c = format.field_0038;
			if (m_8c > 8)
			{
				// The original's jump table accepts 8 too, though the test above excludes it.
				switch (m_8c)
				{
				case 8:
				case 16:
				case 24:
				case 32:
					unsigned char inVideoMemory = videoMemory != 0;
					m_7c = surfMgr->mCreateSurface(format, 32, 32, inVideoMemory);
					m_80 = surfMgr->mCreateSurface(format, 32, 32, inVideoMemory);
					m_84 = surfMgr->mCreateSurface(format, 32, 32, inVideoMemory);
					if (!m_7c || !m_80 || !m_84)
					{
						mDone();
						return 0;
					}
					m_4 = a;
					m_8 = b;
					m_10 = front;
					m_c = 1;
					if (useTimer)
					{
						aClockPart->mSetTimer(25000, 0, &m_timer);
						m_44 = 1;
					}
					return m_c;
				}
			}
			mDone();
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006a3350
void tMouseMgr_Ex::mDone()
{
	while (!m_lock.mAcquire())
		;
	if (m_44)
	{
		m_44 = 0;
		aClockPart->mForgetTimer(&m_timer);
	}
	m_c = 0;
	m_10 = 0;
	if (m_7c)
	{
		m_7c->mRelease();
		m_7c = 0;
	}
	if (m_80)
	{
		m_80->mRelease();
		m_80 = 0;
	}
	if (m_84)
	{
		m_84->mRelease();
		m_84 = 0;
	}
	m_lock.mRelease();

	// MATCH-ONLY: mResetMembers (0x006a30e0, unsorted/fn_006A3000.cpp), which the original expands
	// here; its one definition is in the other unit, so its statements are written out.
	m_c = 0;
	m_d = 0;
	m_10 = 0;
	m_44 = 0;
	m_48 = 0;
	m_4c = 0;
	m_50 = 0;
	m_54 = 0;
	m_58 = 0;
	m_5c = 0;
	m_60 = 0;
	m_64 = 0;
	m_68 = 0;
	m_6c = 0;
	m_70 = 0;
	m_74 = 0;
	m_78 = 0;
	m_7c = 0;
	m_80 = 0;
	m_84 = 0;
	m_88 = 0;
	m_8c = 0;
}

// Saves what is under the cursor and draws the cursor on the surface about to be shown. On success
// the lock stays held.
// FUNCTION: STARFLEETOP 0x006a34b0
unsigned char tMouseMgr_Ex::mPreFlip(tGLSurface *surface)
{
	if (!m_c)
		return 0;
	if (m_d)
		mPostFlip(0);

	tGLRectI rect;
	rect.left = 0;
	rect.top = 0;
	rect.right = 0;
	rect.bottom = 0;
	// MATCH-ONLY: the goto: both failures share one return, apart from the first one's.
	if (!tDMPEvt::mGetLocalMousePos(&rect.left, &rect.top, m_4, m_8))
		goto fail;

	rect.left -= m_68;
	rect.top -= m_6c;
	rect.right = rect.left + m_70;
	rect.bottom = rect.top + m_74;
	while (!m_lock.mAcquire())
		;
	if (!mSaveMouseImage(rect, surface))
	{
		m_58 = 0;
		m_5c = 0;
		m_60 = 0;
		m_64 = 0;
		m_lock.mRelease();
fail:
		return 0;
	}
	mCopyImage(rect, surface, m_84, 0, 0, 1, m_88);
	m_d = 1;
	m_10 = 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006a35c0
void tMouseMgr_Ex::mPostFlip(tGLSurface *surface)
{
	if (m_c)
	{
		m_d = 0;
		m_10 = surface;
		m_lock.mRelease();
	}
}

// FUNCTION: STARFLEETOP 0x006a35e0
void tMouseMgr_Ex::mAsync()
{
	if (m_c && m_10 && m_44)
		mUpdateMouse();
}

// Counts the calls that show the cursor against those that hide it: draws it when the count
// reaches 1 and erases it at 0.
// FUNCTION: STARFLEETOP 0x006a3600
unsigned char tMouseMgr_Ex::mShowCursor(unsigned char show)
{
	if (!m_c)
		return 0;
	while (!m_lock.mAcquire())
		;
	m_78 += show ? 1 : -1;
	if (m_78 == 0)
	{
		tGLRectI &saved = *(tGLRectI *)&m_58;
		mCopyImage(saved, m_10, m_7c, 0, 0, 0, 0);
		saved.left = 0;
		saved.top = 0;
		saved.right = 0;
		saved.bottom = 0;
	}
	else if (m_78 == 1)
	{
		tGLRectI rect;
		rect.left = 0;
		rect.top = 0;
		rect.right = 0;
		rect.bottom = 0;
		if (tDMPEvt::mGetLocalMousePos(&rect.left, &rect.top, m_4, m_8))
		{
			rect.left -= m_68;
			rect.top -= m_6c;
			rect.right = rect.left + m_70;
			rect.bottom = rect.top + m_74;
			if (!InlineIsEmpty(rect))
			{
				mSaveMouseImage(rect, m_10);
				mCopyImage(*(tGLRectI *)&m_58, m_10, m_84, 0, 0, 1, m_88);
			}
		}
	}
	m_lock.mRelease();
	return m_78 > 0;
}

// FUNCTION: STARFLEETOP 0x006a3730
void tMouseMgr_Ex::mEnterCriticalSection()
{
	while (!m_lock.mAcquire())
		;
}

// Moves the cursor's image to the mouse position. When mEraseOldSaveNew sets its flag, the image
// is put together in m_80 first and copied to the surface in one step.
// HYPOTHESIS: 51.48%; the original keeps the three releases of the lock apart, each with its own
// return, and so saves edi only after mGetLocalMousePos. VC6 merges the three here, and saves edi
// on entry, which moves the stack offsets. Early returns, a lock guard, an inlined body, a loop
// and a switch all merge as well.
// FUNCTION: STARFLEETOP 0x006a4140
void tMouseMgr_Ex::mUpdateMouse()
{
	if (!m_lock.mAcquire())
		return;
	if (m_c && m_10 && m_78 > 0)
	{
		tGLRectI rect;
		rect.left = 0;
		rect.top = 0;
		rect.right = 0;
		rect.bottom = 0;
		if (tDMPEvt::mGetLocalMousePos(&rect.left, &rect.top, m_4, m_8))
		{
			rect.left -= m_68;
			rect.top -= m_6c;
			rect.right = rect.left + m_70;
			rect.bottom = rect.top + m_74;
			unsigned char overlap = 0;
			if (mEraseOldSaveNew(rect, &overlap))
			{
				if (overlap)
				{
					tGLRectI image;
					const tGLRectI &saved = *(tGLRectI *)&m_58;
					InlineSetSize(image, saved.right - saved.left, saved.bottom - saved.top);
					mCopyImage(image, m_80, m_84, 0, 0, 1, m_88);
					mCopyImage(*(tGLRectI *)&m_58, m_10, m_80, 0, 0, 0, 0);
					m_lock.mRelease();
					return;
				}
				mCopyImage(*(tGLRectI *)&m_58, m_10, m_84, 0, 0, 1, m_88);
			}
			m_lock.mRelease();
			return;
		}
	}
	m_lock.mRelease();
}
