// Unit:      unsorted/fn_00432F3B.cpp
// Functions: 0x00432f3b to 0x00432fcf, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner is unknown; both globals are the string class 0x0060f810 assigns.
#include "unsorted/fn_0060f640_str.h"

extern fn_0060f640_str g_008f5b20;
extern fn_0060f640_str g_008f5b2c;












// The class is in unsorted/fn_00432f3b_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00432f3b_owner.h"




// FUNCTION: STARFLEETOP 0x00432f3b
fn_0060f640_str &fn_00432f3b_owner::fn_00432f3b(const char *a1, const char *a2)
{
	g_008f5b20.fn_0060f810(a1);
	return g_008f5b2c.fn_0060f810(a2);
}
