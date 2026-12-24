// Unit:      unsorted/nSwitch__tFindUniqueName__tResponse.cpp
// Functions: 0x00723680 to 0x007236e0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tFindUniqueName.h"

// The destructor is implicit: it stores no vtable pointer, so the class declares none.
// FUNCTION: STARFLEETOP 0x00723680 ??1tResponse@tFindUniqueName@nSwitch@@UAE@XZ

// FUNCTION: STARFLEETOP 0x007236e0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nSwitch::tFindUniqueName::tResponse* nSwitch::tFindUniqueName::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
