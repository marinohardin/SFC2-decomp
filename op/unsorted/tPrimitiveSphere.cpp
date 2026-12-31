// Unit:      unsorted/tPrimitiveSphere.cpp
// Functions: 0x004ec275 to 0x004ec28d, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPrimitiveSphere.h"

// FUNCTION: STARFLEETOP 0x004ec275
tPrimitiveSphere::tPrimitiveSphere()
{
}

// FUNCTION: STARFLEETOP 0x004ec28d
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tPrimitiveSphere* tPrimitiveSphere::scalar_deleting_destructor( unsigned char flags )
{
	this->tPrimitiveSphere::~tPrimitiveSphere();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
