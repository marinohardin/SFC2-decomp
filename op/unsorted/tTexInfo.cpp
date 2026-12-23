// Unit:      unsorted/tTexInfo.cpp
// Functions: 0x006b1f60 to 0x006b20c0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// <new> declares operator delete throw(), so the destructor needs no exception frame.
#include <new>
#include "unsorted/tTexInfo.h"
#include "unsorted/tClut.h"

// HYPOTHESIS: the original expands ~tClut in the delete below, which unlinks the entry from
// tClut::fMasterList. tClut.h does not declare that destructor yet, so the unlink is missing here.
// FUNCTION: STARFLEETOP 0x006b1f60
// FUNCTION: STARFLEETOP 0x006b1f80
tTexInfo::~tTexInfo()
{
	if (field_74) {
		delete[] field_74;
		field_74 = 0;
	}
	tClut* clut = field_78;
	if (clut) {
		if (clut->field_4404 > 0 && --clut->field_4404 <= 0)
			delete clut;
		field_78 = 0;
	}
}
