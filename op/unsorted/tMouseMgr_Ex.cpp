// Unit:      unsorted/tMouseMgr_Ex.cpp
// Functions: 0x006a3140 to 0x006a4140, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "Tiger/tclock.h"
#include "unsorted/tDMPEvt.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLRgbQuad.h"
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

	// MATCH-ONLY: mResetMembers (0x006a30e0, unsorted/tMouseMgr_Ex_006A30E0.cpp), which the original expands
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

// FUNCTION: STARFLEETOP 0x006a3750
void tMouseMgr_Ex::mLeaveCriticalSection()
{
	m_lock.mRelease();
}

// MATCH-ONLY: the body of tGLPixFmt's operator()( const tGLRgbQuad& ), which the original expands
// here; its one definition is in another unit (0x004b65af).
static inline unsigned int InlinePackColor(const tGLPixFmt &format, const tGLRgbQuad &color)
{
	return ((color.field_0x02 >> format.field_0004[0].field_0004) << format.field_0004[0].field_0008) |
		((color.field_0x01 >> format.field_0004[1].field_0004) << format.field_0004[1].field_0008) |
		((color.field_0x00 >> format.field_0004[2].field_0004) << format.field_0004[2].field_0008) |
		((color.field_0x03 >> format.field_0004[3].field_0004) << format.field_0004[3].field_0008);
}

// Converts an 8-bit image of up to 32 by 32 pixels into m_84 through its palette, and draws it at
// its old place when the cursor is shown: the original works out the new rectangle and then passes
// the kept one, at +0x58, to mEraseOldSaveNew.
// FUNCTION: STARFLEETOP 0x006a3760
void tMouseMgr_Ex::mSetImage(const unsigned char *image, unsigned int width, unsigned int height, long pitch, const tGLRgbQuad *palette, int hotX, int hotY, unsigned int transparent)
{
	if (!m_c || !m_84 || !image || !palette || width > 32 || height > 32)
		return;

	tGLRectI rect;
	if (!tDMPEvt::mGetLocalMousePos(&rect.left, &rect.top, m_4, m_8))
		return;
	rect.left -= hotX;
	rect.top -= hotY;
	rect.right = rect.left + width;
	rect.bottom = rect.top + height;

	while (!m_lock.mAcquire())
		;
	unsigned char overlap = 0;
	mEraseOldSaveNew(*(tGLRectI *)&m_58, &overlap);

	const tGLPixFmt &format = m_84->mGetPixFmt();
	if (m_84->mLock())
	{
		const int id = format.field_0034;
		const int destPitch = m_84->mGetPitch();
		unsigned char *bits = (unsigned char *)m_84->mGetBitsPtr();
		unsigned int x, y;
		switch (id)
		{
		default:
			for (y = 0; y < height; y++)
			{
				const unsigned char *src = image;
				unsigned char *dst = bits;
				for (x = width; x > 0; x--)
				{
					unsigned int color = InlinePackColor(format, palette[*src++]);
					switch (m_8c)
					{
					case 32:
						*(unsigned int *)dst = color;
						dst += 4;
						break;
					case 24:
						dst[0] = (unsigned char)color;
						dst[1] = (unsigned char)(color >> 8);
						dst[2] = (unsigned char)(color >> 16);
						dst += 3;
						break;
					case 16:
						*(unsigned short *)dst = (unsigned short)color;
						dst += 2;
						break;
					}
				}
				bits += destPitch;
				image += pitch;
			}
			break;
		case 3:
			for (y = 0; y < height; y++)
			{
				const unsigned char *src = image;
				unsigned short *dst = (unsigned short *)bits;
				for (x = width; x > 0; x--)
				{
					const tGLRgbQuad &color = palette[*src++];
					*dst++ = (unsigned short)(((color.field_0x02 >> 3) << 11) | ((color.field_0x01 >> 2) << 5) | (color.field_0x00 >> 3));
				}
				bits += destPitch;
				image += pitch;
			}
			break;
		case 2:
			for (y = 0; y < height; y++)
			{
				const unsigned char *src = image;
				unsigned short *dst = (unsigned short *)bits;
				for (x = width; x > 0; x--)
				{
					const tGLRgbQuad &color = palette[*src++];
					*dst++ = (unsigned short)(((color.field_0x02 >> 3) << 10) | ((color.field_0x01 >> 3) << 5) | (color.field_0x00 >> 3));
				}
				bits += destPitch;
				image += pitch;
			}
			break;
		}
	}
	m_84->mUnlock();

	m_88 = InlinePackColor(format, palette[transparent & 0xff]);
	m_68 = hotX;
	m_6c = hotY;
	m_70 = width;
	m_74 = height;
	if (m_78 > 0)
	{
		if (overlap)
		{
			tGLRectI area;
			const tGLRectI &saved = *(tGLRectI *)&m_58;
			InlineSetSize(area, saved.right - saved.left, saved.bottom - saved.top);
			mCopyImage(area, m_80, m_84, 0, 0, 1, m_88);
			mCopyImage(*(tGLRectI *)&m_58, m_10, m_80, 0, 0, 0, 0);
		}
		else
			mCopyImage(*(tGLRectI *)&m_58, m_10, m_84, 0, 0, 1, m_88);
	}
	m_lock.mRelease();
}

// The same for an image with a mask of one bit per pixel: a set bit makes the pixel transparent,
// through a key color that m_88 keeps.
// FUNCTION: STARFLEETOP 0x006a3be0
void tMouseMgr_Ex::mSetImage(const unsigned char *image, unsigned int width, unsigned int height, long pitch, const tGLRgbQuad *palette, int hotX, int hotY, const unsigned char *mask, long maskPitch)
{
	if (!m_c || !m_84 || !image || !palette || width > 32 || height > 32)
		return;

	tGLRectI rect;
	if (!tDMPEvt::mGetLocalMousePos(&rect.left, &rect.top, m_4, m_8))
		return;
	rect.left -= hotX;
	rect.top -= hotY;
	rect.right = rect.left + width;
	rect.bottom = rect.top + height;

	while (!m_lock.mAcquire())
		;
	const tGLPixFmt &format = m_84->mGetPixFmt();
	unsigned char overlap = 0;
	mEraseOldSaveNew(*(tGLRectI *)&m_58, &overlap);

	tGLRgbQuad key;
	key.field_0x02 = 0xff;
	key.field_0x01 = 0;
	key.field_0x00 = 0xff;
	key.field_0x03 = 0xff;
	m_88 = InlinePackColor(format, key);
	if (m_84->mLock())
	{
		const int id = format.field_0034;
		const int destPitch = m_84->mGetPitch();
		unsigned char *bits = (unsigned char *)m_84->mGetBitsPtr();
		unsigned int x, y;
		switch (id)
		{
		default:
			for (y = 0; y < height; y++)
			{
				const unsigned char *maskSrc = mask;
				const unsigned char *src = image;
				unsigned char *dst = bits;
				unsigned int maskBits = 0;
				for (x = 0; x < width; x++, maskBits <<= 1)
				{
					if (!(x & 7))
						maskBits = *maskSrc++;
					unsigned int color;
					if (!(maskBits & 0x80))
						color = InlinePackColor(format, palette[*src]);
					else
						color = m_88;
					src++;
					switch (m_8c)
					{
					case 32:
						*(unsigned int *)dst = color;
						dst += 4;
						break;
					case 24:
						dst[0] = (unsigned char)color;
						dst[1] = (unsigned char)(color >> 8);
						dst[2] = (unsigned char)(color >> 16);
						dst += 3;
						break;
					case 16:
						*(unsigned short *)dst = (unsigned short)color;
						dst += 2;
						break;
					}
				}
				mask += maskPitch;
				bits += destPitch;
				image += pitch;
			}
			break;
		case 3:
			for (y = 0; y < height; y++)
			{
				const unsigned char *maskSrc = mask;
				unsigned short *dst = (unsigned short *)bits;
				unsigned int maskBits = 0;
				for (x = 0; x < width; x++, maskBits <<= 1)
				{
					if (!(x & 7))
						maskBits = *maskSrc++;
					if (!(maskBits & 0x80))
					{
						const tGLRgbQuad &color = palette[image[x]];
						*dst++ = (unsigned short)(((((unsigned short)(unsigned char)(color.field_0x02 & 0xf8) << 5) | ((unsigned short)color.field_0x01 & 0xfffc)) << 3) | (unsigned short)(color.field_0x00 >> 3));
					}
					else
						*dst++ = (unsigned short)m_88;
				}
				mask += maskPitch;
				bits += destPitch;
				image += pitch;
			}
			break;
		case 2:
			for (y = 0; y < height; y++)
			{
				const unsigned char *maskSrc = mask;
				unsigned short *dst = (unsigned short *)bits;
				unsigned int maskBits = 0;
				for (x = 0; x < width; x++, maskBits <<= 1)
				{
					if (!(x & 7))
						maskBits = *maskSrc++;
					if (!(maskBits & 0x80))
					{
						const tGLRgbQuad &color = palette[image[x]];
						*dst++ = (unsigned short)(((((unsigned short)color.field_0x02 & 0xfff8) << 5 | ((unsigned short)color.field_0x01 & 0xfff8)) << 2) | (unsigned short)(color.field_0x00 >> 3));
					}
					else
						*dst++ = (unsigned short)m_88;
				}
				mask += maskPitch;
				bits += destPitch;
				image += pitch;
			}
			break;
		}
	}
	m_84->mUnlock();

	m_68 = hotX;
	m_6c = hotY;
	m_70 = width;
	m_74 = height;
	if (m_78 > 0)
	{
		if (overlap)
		{
			tGLRectI area;
			const tGLRectI &saved = *(tGLRectI *)&m_58;
			InlineSetSize(area, saved.right - saved.left, saved.bottom - saved.top);
			mCopyImage(area, m_80, m_84, 0, 0, 1, m_88);
			mCopyImage(*(tGLRectI *)&m_58, m_10, m_80, 0, 0, 0, 0);
		}
		else
			mCopyImage(*(tGLRectI *)&m_58, m_10, m_84, 0, 0, 1, m_88);
	}
	m_lock.mRelease();
}

// Moves the cursor's image to the mouse position.When mEraseOldSaveNew sets its flag, the image
// is put together in m_80 first and copied to the surface in one step.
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
				}
				else
					mCopyImage(*(tGLRectI *)&m_58, m_10, m_84, 0, 0, 1, m_88);
			}
			m_lock.mRelease();
			return;
		}
	}
	m_lock.mRelease();
}
