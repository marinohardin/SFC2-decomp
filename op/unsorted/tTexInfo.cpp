// Unit:      unsorted/tTexInfo.cpp
// Functions: 0x006b1f60 to 0x006b20c0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// <new> declares operator delete throw(), so the destructor needs no exception frame.
#include <new>
#include "unsorted/tTexInfo.h"
#include "unsorted/tClut.h"

// FUNCTION: STARFLEETOP 0x006b1f60
// FUNCTION: STARFLEETOP 0x006b1f80
tTexInfo::~tTexInfo()
{
	if (field_74) {
		delete[] field_74;
		field_74 = 0;
	}
	if (field_78) {
		tClut* clut = field_78;
		if (clut->field_4404 > 0 && --clut->field_4404 <= 0)
			delete clut;
		field_78 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x006b2010
unsigned char tTexInfo::mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries)
{
	unsigned char result = tSysMemSurf::mSetPaletteEntries(start, count, entries);
	if (result) {
		tClut* clut = field_78;
		if (memcmp(field_60, clut->field_4004, sizeof(clut->field_4004)) != 0) {
			if (clut->field_4404 > 0 && --clut->field_4404 <= 0)
				delete clut;
			field_78 = tClut::mNew(field_60);
			if (!field_78)
				return 0;
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x006b20c0
unsigned char tTexInfo::mSetSurfaceDesc(const tGLPixFmt& format, unsigned int width, unsigned int height, long pitch, void* bits, const tGLRgbQuad* palette, unsigned int count)
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x006b20d0
unsigned char tTexInfo::mSetProperties(int width, int height, const tGLRgbQuad* palette)
{
	int size = width * height;
	if (size <= 0)
		return 0;
	int oldSize = field_6c * field_70;
	if (oldSize != size && field_74) {
		delete[] field_74;
		field_74 = 0;
		field_6c = 0;
		field_70 = 0;
		field_68 = 0;
	}
	if (!field_74) {
		field_74 = new unsigned char[size];
		if (!field_74)
			return 0;
	}
	field_6c = width;
	field_70 = height;
	field_68 = 0;
	for (int bits = width - 1; bits & 1; bits >>= 1)
		field_68++;
	// MATCH-ONLY: the pointer makes the width and the pixels be read again below; an inlined setter
	// of tGLRectI would do the same
	tGLRectI* bounds = &field_08;
	bounds->left = 0;
	bounds->top = 0;
	bounds->right = width;
	bounds->bottom = height;
	field_58 = field_74;
	field_5c = field_6c;
	memcpy(field_60, palette, 256 * sizeof(tGLRgbQuad));
	if (!field_78) {
		field_78 = tClut::mNew(palette);
		if (!field_78)
			return 0;
	} else {
		tClut* clut = field_78;
		if (memcmp(palette, clut->field_4004, sizeof(clut->field_4004)) != 0) {
			if (clut->field_4404 > 0 && --clut->field_4404 <= 0)
				delete clut;
			field_78 = tClut::mNew(palette);
			if (!field_78)
				return 0;
		}
	}
	return 1;
}
