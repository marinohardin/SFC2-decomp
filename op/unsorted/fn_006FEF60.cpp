// Unit:      unsorted/fn_006FEF60.cpp
// Functions: 0x006fef60 to 0x006fefb0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006fef80 is not defined in a unit yet.
void fn_006fef80();

// FUNCTION: STARFLEETOP 0x006fef70
void fn_006fef70()
{
	atexit(fn_006fef80);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc44; its name is not known.
// FUNCTION: STARFLEETOP 0x006fefb0
// FUNCTION: STARFLEETOP 0x006fefa0
fn_0074d8ad_Object g_00c7fc44;
