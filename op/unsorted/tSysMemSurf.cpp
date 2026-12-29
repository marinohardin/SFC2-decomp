//	tSysMemSurf.cpp: tSysMemSurf members (original file unknown).

#include <stdlib.h>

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

// FUNCTION: STARFLEETOP 0x006a2a80
void* tGLSurface::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tGLSurface::~tGLSurface();
	if (flags & 1)
		::operator delete(this);
	return this;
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

// FUNCTION: STARFLEETOP 0x006a2ae0
int tSysMemSurf::mRelease()
{
	if (!field_04)
		return 0;
	if (field_04 == 1) {
		delete this;
		return 0;
	}
	return --field_04;
}

// FUNCTION: STARFLEETOP 0x006a2b00
unsigned char tSysMemSurf::mUnlock()
{
	if (!field_54) {
		return 0;
	}

	field_54--;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006a2b20
unsigned char tSysMemSurf::mSetSurfaceDesc(const tGLPixFmt& format, unsigned int width, unsigned int height, long pitch, void* bits, const tGLRgbQuad* palette, unsigned int count)
{
	if (abs(pitch) < abs(((format.field_0038 * width + 8) >> 4) << 1)) {
		return 0;
	}

	if (!bits || !pitch || !width || !height || !format.field_0034 || !format.field_0038) {
		return 0;
	}

	field_18 = format;
	SetRectI(field_08, 0, 0, width, height);
	field_54 = 0;
	field_58 = bits;
	field_5c = pitch;

	// MATCH-ONLY: reading the id through a reference keeps the stores above before it; an inlined
	// accessor of tGLPixFmt would do the same
	const tGLPixFmt& pixFmt = field_18;
	if (pixFmt.field_0034 == 1) {
		if (!field_60) {
			field_60 = new tGLRgbQuad[256];
		}

		if (field_60 && palette) {
			if (count > 256) {
				count = 256;
			}

			for (int i = 0; i < (int)count; i++) {
				field_60[i] = palette[i];
			}
		}
	}
	else if (field_60) {
		delete[] field_60;
		field_60 = 0;
	}

	return 1;
}

// FUNCTION: STARFLEETOP 0x006a2aa0
// FUNCTION: STARFLEETOP 0x006a2c90
tSysMemSurf::~tSysMemSurf()
{
	if (field_60) {
		delete[] field_60;
	}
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
