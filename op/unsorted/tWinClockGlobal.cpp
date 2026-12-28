// Unit:      unsorted/tWinClockGlobal.cpp
// Functions: 0x006fe210 to 0x006fe250, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tWinClockGlobal.h"

// FUNCTION: STARFLEETOP 0x006fe210
tWinClockGlobal::tWinClockGlobal() : tWinClock()
{
}

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x006fe230
tWinClockGlobal* tWinClockGlobal::fn_006fe230( unsigned int flags )
{
	this->tWinClockGlobal::~tWinClockGlobal();
	if ( flags & 1 )
		operator delete( this );
	return this;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x006fe250
tWinClockGlobal::~tWinClockGlobal()
{
}
