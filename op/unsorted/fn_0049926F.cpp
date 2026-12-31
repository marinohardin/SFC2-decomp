// Unit:      unsorted/fn_0049926F.cpp
// Functions: 0x0049926f to 0x0049926f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHETTacticalSubState.h"

extern "C" int atexit(void (*func)(void));

extern tHETTacticalSubState g_009174d8;

// HYPOTHESIS: the atexit registration and the destructor wrapper of g_009174d8, written as
// functions.
void fn_0049927b();

// FUNCTION: STARFLEETOP 0x0049926f
void fn_0049926f()
{
	atexit(fn_0049927b);
}

// FUNCTION: STARFLEETOP 0x0049927b
void fn_0049927b()
{
	g_009174d8.~tHETTacticalSubState();
}
