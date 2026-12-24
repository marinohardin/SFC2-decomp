// Unit:      Common/Stats/StatTracker.cpp
// Functions: 0x0070f440 to 0x0070f4a0, 4 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tStatTracker.h"

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0070f460
tStatTracker* tStatTracker::fn_0070f460( unsigned int flags )
{
	this->tStatTracker::~tStatTracker();
	if ( flags & 1 )
		operator delete( this );
	return this;
}
#pragma inline_depth()
