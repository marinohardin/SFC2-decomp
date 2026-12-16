#include "unsorted/tGLDC.h"

// FUNCTION: STARFLEETOP 0x006a0110
tGLSurface *tGLDC::mGetSurface()
{
	return m28;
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
