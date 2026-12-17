// Unit:      unsorted/fn_0072E000.cpp
// Functions: 0x0072e140 to 0x0072e790, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0072e680 is not defined in a unit yet.
void fn_0072e680();

// FUNCTION: STARFLEETOP 0x0072e670
void fn_0072e670()
{
	atexit(fn_0072e680);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fde4; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e6b0
// FUNCTION: STARFLEETOP 0x0072e6a0
fn_0074d8ad_Object g_00c7fde4;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fde9; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e750
// FUNCTION: STARFLEETOP 0x0072e740
fn_0074d41f_Object g_00c7fde9;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fde8; its name is not known.
// FUNCTION: STARFLEETOP 0x0072e790
// FUNCTION: STARFLEETOP 0x0072e780
fn_0074d8ad_Object g_00c7fde8;
