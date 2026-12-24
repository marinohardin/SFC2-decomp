// Unit:      unsorted/nSwitch__tObjectDirectory.cpp
// Functions: 0x00727a90 to 0x00727d20, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Switch/ObjectDirectory.h"

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00727d00
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tObjectDirectory* tObjectDirectory::scalar_deleting_destructor( unsigned char flags )
{
	this->tObjectDirectory::~tObjectDirectory();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
