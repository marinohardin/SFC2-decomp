// Unit:      unsorted/fn_006FD2D0.cpp
// Functions: 0x006fd2d0 to 0x006fd320, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006fd2f0 is not defined in a unit yet.
void fn_006fd2f0();

// FUNCTION: STARFLEETOP 0x006fd2e0
void fn_006fd2e0()
{
	atexit(fn_006fd2f0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f89c; its name is not known.
// FUNCTION: STARFLEETOP 0x006fd320
// FUNCTION: STARFLEETOP 0x006fd310
fn_0074d8ad_Object g_00c7f89c;
