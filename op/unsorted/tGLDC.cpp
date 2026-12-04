#include "unsorted/tGLDC.h"

// FUNCTION: STARFLEETOP 0x006a0110
tGLSurface *tGLDC::mGetSurface()
{
	return m28;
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
