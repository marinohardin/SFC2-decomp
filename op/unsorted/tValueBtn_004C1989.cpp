// Unit:      unsorted/tValueBtn_004C1989.cpp
// Functions: 0x004c1989 to 0x004c198f, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tValueBtn.h"

extern unsigned char g_00c69354;	// HYPOTHESIS: only its address is used, so its type is not known

// FUNCTION: STARFLEETOP 0x004c1989
void *tValueBtn::vfunction41()
{
	return &g_00c69354;
}
