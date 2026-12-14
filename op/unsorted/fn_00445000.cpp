// Unit:      unsorted/fn_00445000.cpp
// Functions: 0x00445039 to 0x00445464, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsFighter.h"

// HYPOTHESIS: the types; the original loads the float at 0x007959cc and pops two dword
// arguments it does not read.
// FUNCTION: STARFLEETOP 0x00445039
float tShipSystemsFighter::vfunction110( int, int )
{
    return 1.0f;
}
