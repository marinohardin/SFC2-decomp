// Unit:      unsorted/fn_00435A62.cpp
// Functions: 0x00435a62 to 0x00435b29, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00435af6_Object.h"





// FUNCTION: STARFLEETOP 0x00435ae0
// FUNCTION: STARFLEETOP 0x00435ad6
fn_00435af6_Object g_008ff168;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00435b35 is not defined in a unit yet.
void fn_00435b35();

// FUNCTION: STARFLEETOP 0x00435b29
void fn_00435b29()
{
	atexit(fn_00435b35);
}
