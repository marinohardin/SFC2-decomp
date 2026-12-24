// Unit:      unsorted/tGenericRect.cpp
// Functions: 0x004c3f1c to 0x004c3f38, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGenericRect.h"

// FUNCTION: STARFLEETOP 0x004c3f1c
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tGenericRect* tGenericRect::scalar_deleting_destructor( unsigned char flags )
{
	this->tGenericRect::~tGenericRect();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x004c3f38 ??1tGenericRect@@UAE@XZ

// MATCH-ONLY: never called; constructing the class makes VC6 emit its vftable and with it the
// implicit destructor above.
tGenericRect* fn_new_generic_rect()
{
	return new tGenericRect;
}
