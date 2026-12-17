// Unit:      unsorted/fn_0040F000.cpp
// Functions: 0x0040f102 to 0x0040f10c, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tZipInfoMgr.h"

// FUNCTION: STARFLEETOP 0x0040f102
tZipInfoMgr g_008e0678;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0040f118 is not defined in a unit yet.
void fn_0040f118();

// FUNCTION: STARFLEETOP 0x0040f10c
void fn_0040f10c()
{
	atexit(fn_0040f118);
}
