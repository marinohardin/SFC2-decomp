// Unit:      unsorted/tMetaClientBriefing.cpp
// Functions: 0x00600396 to 0x006003bb, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientBriefing.h"

// FUNCTION: STARFLEETOP 0x00600396
tMetaClientBriefing::tMetaClientBriefing()
{
}

// FUNCTION: STARFLEETOP 0x0060039f
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tMetaClientBriefing* tMetaClientBriefing::scalar_deleting_destructor( unsigned char flags )
{
	this->tMetaClientBriefing::~tMetaClientBriefing();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x006003bb
tMetaClientBriefing::~tMetaClientBriefing()
{
}
