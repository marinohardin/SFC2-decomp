// Unit:      unsorted/fn_00727000.cpp
// Functions: 0x00727010 to 0x007270b0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdd8; its name is not known.
// FUNCTION: STARFLEETOP 0x00727030
// FUNCTION: STARFLEETOP 0x00727020
// FUNCTION: STARFLEETOP 0x00727010
fn_0074d8ad_Object g_00c7fdd8;



// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00727090
void fn_00727090()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x007270a0
void fn_007270a0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x007270b0
void fn_007270b0()
{
	atexit(fn_004bd431);
}
