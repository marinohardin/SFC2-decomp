// Unit:      unsorted/fn_00726000.cpp
// Functions: 0x007260f0 to 0x00726140, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00726110 is not defined in a unit yet.
void fn_00726110();

// FUNCTION: STARFLEETOP 0x00726100
void fn_00726100()
{
	atexit(fn_00726110);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdc8; its name is not known.
// FUNCTION: STARFLEETOP 0x00726140
// FUNCTION: STARFLEETOP 0x00726130
fn_0074d8ad_Object g_00c7fdc8;
