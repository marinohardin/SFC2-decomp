// Unit:      unsorted/twClock.cpp
// Functions: 0x00434ebd to 0x00434ef2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define TCLOCKPART_INLINE_DESTRUCTOR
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

// MATCH-ONLY: the class's implicit or inline empty destructor, written out to carry the claims.
// HYPOTHESIS: tClockPart's is inline and empty, so this one stores only that class's vftable; the
// deleting destructor (0x00434ef2) calls it, and the bodies of the two classes are one by folding.
// FUNCTION: STARFLEETOP 0x00434ef2
// FUNCTION: STARFLEETOP 0x00434f0e
inline twClock::~twClock( void )
{
}
