// Unit:      unsorted/tDebugPart.cpp
// Functions: 0x0062a9e0 to 0x0062a9f0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TDEBUGPART_OWN_UNIT	// MATCH-ONLY: for 0x0062a9e0
#include "Tiger/tsay.h"

// MATCH-ONLY: the original calls the destructor out of line, so the inline one is not expanded here.
#pragma inline_depth( 0 )
// FUNCTION: STARFLEETOP 0x0062a9f0
void* tDebugPart::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tDebugPart::~tDebugPart();
	if (flags & 1)
		::operator delete(this);
	return this;
}
#pragma inline_depth()
