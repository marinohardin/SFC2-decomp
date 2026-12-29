// Unit:      unsorted/tWinClock.cpp
// Functions: 0x006fe030 to 0x006fe040, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tWinClock.h"

// FUNCTION: STARFLEETOP 0x006fe030
tWinClock::tWinClock()
{
}

// HYPOTHESIS: the destructor adds nothing to the base's, which the original calls directly.
// FUNCTION: STARFLEETOP 0x006fe040
void* tWinClock::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tClock::~tClock();
	if (flags & 1)
		::operator delete(this);
	return this;
}
