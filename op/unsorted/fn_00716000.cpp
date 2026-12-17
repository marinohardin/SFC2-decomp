// Unit:      unsorted/fn_00716000.cpp
// Functions: 0x00716040 to 0x007161e0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x007161b0 is not defined in a unit yet.
void fn_007161b0();

// FUNCTION: STARFLEETOP 0x007161a0
void fn_007161a0()
{
	atexit(fn_007161b0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd94; its name is not known.
// FUNCTION: STARFLEETOP 0x007161e0
// FUNCTION: STARFLEETOP 0x007161d0
fn_0074d8ad_Object g_00c7fd94;
