// Unit:      unsorted/fn_006F2000.cpp
// Functions: 0x006f20b0 to 0x006f2860, 52 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006f2700 is not defined in a unit yet.
void fn_006f2700();

// FUNCTION: STARFLEETOP 0x006f26f0
void fn_006f26f0()
{
	atexit(fn_006f2700);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f3b0; its name is not known.
// FUNCTION: STARFLEETOP 0x006f2730
// FUNCTION: STARFLEETOP 0x006f2720
fn_0074d8ad_Object g_00c7f3b0;
