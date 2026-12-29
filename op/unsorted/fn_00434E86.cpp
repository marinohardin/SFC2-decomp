// Unit:      unsorted/fn_00434E86.cpp
// Functions: 0x00434e86 to 0x00434eb3, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00434e92 is not defined in a unit yet.
void fn_00434e92();

// FUNCTION: STARFLEETOP 0x00434e86
void fn_00434e86()
{
	atexit(fn_00434e92);
}

#include "Tiger/twClock.h"

// HYPOTHESIS: the clock part at 0x00905ad8; its name is not known.
// FUNCTION: STARFLEETOP 0x00434eb3
twClock g_00905ad8;
