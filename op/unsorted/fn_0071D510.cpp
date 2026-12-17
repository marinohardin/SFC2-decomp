// Unit:      unsorted/fn_0071D510.cpp
// Functions: 0x0071d510 to 0x0071d560, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0071d530 is not defined in a unit yet.
void fn_0071d530();

// FUNCTION: STARFLEETOP 0x0071d520
void fn_0071d520()
{
	atexit(fn_0071d530);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdac; its name is not known.
// FUNCTION: STARFLEETOP 0x0071d560
// FUNCTION: STARFLEETOP 0x0071d550
fn_0074d8ad_Object g_00c7fdac;
