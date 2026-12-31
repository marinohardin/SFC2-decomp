// Unit:      unsorted/fn_0070A000.cpp
// Functions: 0x0070a9c0 to 0x0070ac70, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070abf0
void fn_0070abf0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070ac00
void fn_0070ac00()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc9d; its name is not known.
// FUNCTION: STARFLEETOP 0x0070ac40
// FUNCTION: STARFLEETOP 0x0070ac30
// FUNCTION: STARFLEETOP 0x0070ac20
fn_0074d41f_Object g_00c7fc9d;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc9c; its name is not known.
// FUNCTION: STARFLEETOP 0x0070ac80
// FUNCTION: STARFLEETOP 0x0070ac70
// FUNCTION: STARFLEETOP 0x0070ac60
fn_0074d8ad_Object g_00c7fc9c;
