//	tSysMemSurf.cpp: tSysMemSurf members (original file unknown).

#include "unsorted/tSysMemSurf.h"
#include "unsorted/tGLRgbQuad.h"

// MATCH-ONLY: a setter inlined through a reference keeps the two stores before it in place
static inline void SetRectI(tGLRectI& rect, int left, int top, int right, int bottom)
{
	rect.left = left;
	rect.top = top;
	rect.right = right;
	rect.bottom = bottom;
}

// FUNCTION: STARFLEETOP 0x006a2a00
tSysMemSurf::tSysMemSurf()
	: field_18(tGLPixFmt::ePixFmtID(0))
{
	field_04 = 1;
	SetRectI(field_08, 0, 0, 0, 0);
	field_54 = 0;
	field_58 = 0;
	field_5c = 0;
	field_60 = 0;
}

// FUNCTION: STARFLEETOP 0x006a2ac0
unsigned char tSysMemSurf::mLock()
{
	if (!field_58) {
		return 0;
	}

	field_54++;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006a2d00
unsigned char tSysMemSurf::mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries)
{
	if (!field_60 || start + count > 256) {
		return 0;
	}

	for (unsigned long i = start; i < start + count; i++) {
		field_60[i] = *entries++;
	}

	return 1;
}

// FUNCTION: STARFLEETOP 0x006a2d50
unsigned char tSysMemSurf::mGetPaletteEntries(unsigned long start, unsigned long count, tGLRgbQuad* entries)
{
	if (!field_60 || start + count > 256) {
		return 0;
	}

	for (unsigned long i = start; i < start + count; i++, entries++) {
		*entries = field_60[i];
	}

	return 1;
}
