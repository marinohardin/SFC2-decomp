// Unit:      unsorted/nSwitch__tUniqueName.cpp
// Functions: 0x00714f10 to 0x00715ed0, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/nSwitch__tUniqueName.h"

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00714f10
void* tUniqueName::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tUniqueName::~tUniqueName();
	if (flags & 1)
		::operator delete(this);
	return this;
}

}
