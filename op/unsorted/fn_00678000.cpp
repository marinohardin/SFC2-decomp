// Unit:      unsorted/fn_00678000.cpp
// Functions: 0x00678040 to 0x006780a0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tCastMgr.h"

// FUNCTION: STARFLEETOP 0x00678080
void* tCastMgr::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tCastMgr::~tCastMgr();
	if (flags & 1)
		::operator delete(this);
	return this;
}
