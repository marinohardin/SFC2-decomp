// Unit:      unsorted/fn_004F3EDA.cpp
// Functions: 0x004f3eda to 0x004f3eda, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Fissure.h"

// HYPOTHESIS: the original returns the new effect as an int; its symbol in the table is ?fn_004f3eda@@YAHXZ.
// FUNCTION: STARFLEETOP 0x004f3eda
int fn_004f3eda()
{
	return (int)new tFx_Fissure;
}
