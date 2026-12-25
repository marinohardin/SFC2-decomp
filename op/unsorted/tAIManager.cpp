// Unit:      unsorted/tAIManager.cpp
// Functions: 0x005225e2 to 0x005225fe, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIManager.h"
// The class is in unsorted/tAIManager.h; empty lines keep the line numbers.






















// FUNCTION: STARFLEETOP 0x005225e2
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tAIManager* tAIManager::scalar_deleting_destructor( unsigned char flags )
{
	this->tAIManager::~tAIManager();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005225fe
tAIManager::~tAIManager()
{
	delete field_16bc;
	delete field_16b8;
}
