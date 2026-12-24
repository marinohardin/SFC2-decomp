// Unit:      unsorted/tIntTag.cpp
// Functions: 0x0062dd80 to 0x0062dd80, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tTagInfo.h"

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0062dd80
tIntTag* tIntTag::fn_0062dd80( unsigned int flags )
{
	this->tTagInfo::~tTagInfo();
	if ( flags & 1 )
		operator delete( this );
	return this;
}
#pragma inline_depth()
