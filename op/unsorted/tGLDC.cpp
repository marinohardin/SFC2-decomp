#define TUNIFONT_DTOR_OUT_OF_LINE	// MATCH-ONLY: see Tiger/tUniFont.h
#define TGLPIXFMT_PLAIN_DESTRUCTOR	// MATCH-ONLY: 0x0069ff40 expands the destructor (unsorted/tGLPixFmt.h)
#include "unsorted/tGLDC.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"

// FUNCTION: STARFLEETOP 0x0069ff20
// FUNCTION: STARFLEETOP 0x0069ff40
tGLDC::~tGLDC()
{
}

// FUNCTION: STARFLEETOP 0x006a0110
tGLSurface *tGLDC::mGetSurface()
{
	return m28;
}

// FUNCTION: STARFLEETOP 0x006a0120
long tGLDC::mGetSurfaceWidth()
{
	if (m28 != 0)
	{
		const tGLRectI &bounds = m28->mGetBounds();
		int width = bounds.right - bounds.left;
		return width < 0 ? 0 : width;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006a0150
long tGLDC::mGetSurfaceHeight()
{
	if (m28 != 0)
	{
		const tGLRectI &bounds = m28->mGetBounds();
		int height = bounds.bottom - bounds.top;
		return height < 0 ? 0 : height;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006a0220
const tGLRectI &tGLDC::mGetClipRect()
{
	return *(const tGLRectI *)(m7c + 0x10);
}

// FUNCTION: STARFLEETOP 0x006a0230
tUniFont &tGLDC::mFont()
{
	return m68;
}

// FUNCTION: STARFLEETOP 0x006a0240
tGLRgbQuad tGLDC::mSetFgColor(const tGLRgbQuad &color)
{
	tGLRgbQuad previous = m14;
	m14 = color;
	if (m28 != 0)
		m18 = m28->mRGBToNative(m14);
	else
		m24[0] = 1;
	return previous;
}

// FUNCTION: STARFLEETOP 0x006a0280
tGLRgbQuad tGLDC::mSetBgColor(const tGLRgbQuad &color)
{
	tGLRgbQuad previous = m1c;
	m1c = color;
	if (m28 != 0)
		m20 = m28->mRGBToNative(m1c);
	else
		m24[0] = 1;
	return previous;
}

// FUNCTION: STARFLEETOP 0x006a02c0
tGLRgbQuad tGLDC::mGetFgColor()
{
	return m14;
}

// FUNCTION: STARFLEETOP 0x006a02d0
tGLRgbQuad tGLDC::mGetBgColor()
{
	return m1c;
}

// FUNCTION: STARFLEETOP 0x006a02e0
unsigned char tGLDC::mEnableOpaqueBkgnd(unsigned char enable)
{
	unsigned char previous = (unsigned char)m08;
	m08 = enable;
	return previous;
}

// FUNCTION: STARFLEETOP 0x006a0300
unsigned long tGLDC::mSetTextAlign(unsigned long align)
{
	unsigned long previous = m04;
	m04 = align;
	return previous;
}

// FUNCTION: STARFLEETOP 0x006a0310
void tGLDC::mMoveTo(int x, int y)
{
	m0c = x;
	m10 = y;
}

// FUNCTION: STARFLEETOP 0x006a0330
void tGLDC::mMoveToY(int y)
{
	m10 = y;
}

// FUNCTION: STARFLEETOP 0x006a0340
void tGLDC::mGetCurrentPosition(int *x, int *y)
{
	if (x != 0)
		*x = m0c;
	if (y != 0)
		*y = m10;
}

// FUNCTION: STARFLEETOP 0x006a0360
unsigned char tGLDC::mTextOut(int x, int y, const char *text, int count, int flags)
{
	return _mTextOut(m04, flags, x, y, text, 0, count);
}

// FUNCTION: STARFLEETOP 0x006a0390
unsigned char tGLDC::mTextOut(int x, int y, const unsigned short *text, int count, int flags)
{
	return _mTextOut(m04, flags, x, y, text, 1, count);
}

// FUNCTION: STARFLEETOP 0x006a03c0
unsigned char tGLDC::mFillRect(const tGLRectI *rect, const tGLRgbQuad *color)
{
	tGLSurface *surface = m28;
	if (surface == 0)
		return 0;
	return surface->mFillRect(color == 0 ? m18 : surface->mRGBToNative(*color), rect);
}

// FUNCTION: STARFLEETOP 0x006a0410
unsigned char tGLDC::mCopyBits(const tGLRectI &rect, tGLDC &source, int x, int y)
{
	tGLSurface *from = source.mGetSurface();
	tGLSurface *to = mGetSurface();
	if (from != 0 && to != 0)
		return to->mCopyBits(rect, from, x, y);
	return 0;
}
