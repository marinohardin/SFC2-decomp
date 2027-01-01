// Unit:      unsorted/fn_005F4634.cpp
// Functions: 0x005f4634 to 0x005f4639, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global whose destructor is the one folded at
// 0x004bd431; the global is not identified.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f4628
void fn_005f4628()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005f4634 _$E2

// HYPOTHESIS: a global matrix at 0x00c39820; its name is not known.
// FUNCTION: STARFLEETOP 0x005f4639
tMatrix g_00c39820;
