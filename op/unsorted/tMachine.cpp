// Unit:      unsorted/tMachine.cpp
// Functions: 0x0067eb80 to 0x0067f490, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#define TMACHINE_SPELLED_DELETING_DESTRUCTOR	// MATCH-ONLY: declares the member defined below
#include "unsorted/tVisGroup.h"

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0067eb80
void *tMachine::scalar_deleting_destructor( unsigned char flags )
{
	this->tMachine::~tMachine();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
