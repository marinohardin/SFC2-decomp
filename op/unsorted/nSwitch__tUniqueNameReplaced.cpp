// Unit:      unsorted/nSwitch__tUniqueNameReplaced.cpp
// Functions: 0x00722fe0 to 0x00723090, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tUniqueNameReplaced.h"

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00723090
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tUniqueNameReplaced* tUniqueNameReplaced::scalar_deleting_destructor( unsigned char flags )
{
	this->tUniqueNameReplaced::~tUniqueNameReplaced();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
