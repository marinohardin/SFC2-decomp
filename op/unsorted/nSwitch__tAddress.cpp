// Unit:      unsorted/nSwitch__tAddress.cpp
// Functions: 0x00716bc0 to 0x00716f00, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/nSwitch__tAddress.h"

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00716bc0
void* tAddress::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tAddress::~tAddress();
	if (flags & 1)
		::operator delete(this);
	return this;
}

}
