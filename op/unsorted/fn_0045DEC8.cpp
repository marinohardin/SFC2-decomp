// Unit:      unsorted/fn_0045DEC8.cpp
// Functions: 0x0045dec8 to 0x0045df74, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Campaign.h"

extern tState_Campaign g_0090bfd8;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_Campaign global.
// FUNCTION: STARFLEETOP 0x0045dec8
tState_Campaign *fn_0045dec8()
{
	return &g_0090bfd8;
}
