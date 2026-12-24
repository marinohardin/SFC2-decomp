// Unit:      unsorted/nSwitch__tAsyncProcedure.cpp
// Functions: 0x007186f0 to 0x007187a0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "Switch/AsyncProcedure.h"

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00718780
void* tAsyncProcedure::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tAsyncProcedure::~tAsyncProcedure();
	if (flags & 1)
		::operator delete(this);
	return this;
}

}
