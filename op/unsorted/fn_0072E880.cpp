// Unit:      unsorted/fn_0072E880.cpp
// Functions: 0x0072e880 to 0x0072eaa0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0072e8f0 is not defined in a unit yet.
void fn_0072e8f0();

// FUNCTION: STARFLEETOP 0x0072e8e0
void fn_0072e8e0()
{
	atexit(fn_0072e8f0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdec; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e920
// FUNCTION: STARFLEETOP 0x0072e910
fn_0074d8ad_Object g_00c7fdec;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdf1; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e960
// FUNCTION: STARFLEETOP 0x0072e950
fn_0074d41f_Object g_00c7fdf1;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdf0; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e9a0
// FUNCTION: STARFLEETOP 0x0072e990
fn_0074d8ad_Object g_00c7fdf0;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdf5; its name is not known.
// FUNCTION: STARFLEETOP 0x0072ea10
// FUNCTION: STARFLEETOP 0x0072ea00
fn_0074d41f_Object g_00c7fdf5;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdf4; its name is not known.
// FUNCTION: STARFLEETOP 0x0072ea50
// FUNCTION: STARFLEETOP 0x0072ea40
fn_0074d8ad_Object g_00c7fdf4;
