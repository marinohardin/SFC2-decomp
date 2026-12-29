// Unit:      unsorted/tNetControl_00434042.cpp
// Functions: 0x00434042 to 0x00434042, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetControl.h"

extern int g_008f5b84;	// HYPOTHESIS: the local player's id

// FUNCTION: STARFLEETOP 0x00434042
void tNetControl::fn_00434042()
{
	field_8D00->fn_vtbl_54( g_008f5b84 );
	fn_0043127f();
}
