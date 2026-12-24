// Unit:      unsorted/tServCharacter.cpp
// Functions: 0x00541d33 to 0x0054258b, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServCharacter.h"

// FUNCTION: STARFLEETOP 0x00541d33
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tServCharacter* tServCharacter::scalar_deleting_destructor( unsigned char flags )
{
	this->tServCharacter::~tServCharacter();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
