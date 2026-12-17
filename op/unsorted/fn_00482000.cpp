// Unit:      unsorted/fn_00482000.cpp
// Functions: 0x00482133 to 0x00482a2e, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Skirmish.h"

// FUNCTION: STARFLEETOP 0x00482a18
// FUNCTION: STARFLEETOP 0x00482a0e
tState_Skirmish g_00914290;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_Skirmish global.
// FUNCTION: STARFLEETOP 0x00482a2e
tState_Skirmish *fn_00482a2e()
{
	return &g_00914290;
}
