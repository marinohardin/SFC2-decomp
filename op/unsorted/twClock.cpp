// Unit:      unsorted/twClock.cpp
// Functions: 0x00434ebd to 0x00434ef2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/twClock.h"

// FUNCTION: STARFLEETOP 0x00434ebd
twClock::twClock( void )
{
}

// HYPOTHESIS: this is the override of tPart's slot 3, mIsCommon; the body casts to tClockPart.
// FUNCTION: STARFLEETOP 0x00434ecf
iTruth	twClock::mIsCommon( tPart *otherPart )
{
	return IsCastableAs( otherPart, tClockPart );
}
