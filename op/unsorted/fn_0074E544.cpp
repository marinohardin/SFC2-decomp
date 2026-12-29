// Unit:      unsorted/fn_0074E544.cpp
// Functions: 0x0074e544 to 0x0074eff0, 27 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

// HYPOTHESIS: the shared cleanup registered at exit, as at 0x005fbc4c.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0074e544
void fn_0074e544()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0074e550
void fn_0074e550()
{
	atexit(fn_004bd431);
}
