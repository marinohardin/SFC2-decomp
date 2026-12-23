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
