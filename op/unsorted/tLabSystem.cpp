// Unit:      unsorted/tLabSystem.cpp
// Functions: 0x00444ce3 to 0x00444ce3, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tLabSystem.h"

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member. The original calls the base's
// out-of-line destructor, so the inline one is not expanded here.
#pragma inline_depth( 0 )
// FUNCTION: STARFLEETOP 0x00444ce3
tLabSystem* tLabSystem::scalar_deleting_destructor( unsigned char flags )
{
	this->tRepairableShipSystem::~tRepairableShipSystem();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()
