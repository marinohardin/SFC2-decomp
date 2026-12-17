// Unit:      unsorted/fn_0040AA23.cpp
// Functions: 0x0040aa23 to 0x0040aa67, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tZipInfoMgr.h"

// FUNCTION: STARFLEETOP 0x0040aa23
tZipInfoMgr g_00894a18;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0040aa39 is not defined in a unit yet.
void fn_0040aa39();

// FUNCTION: STARFLEETOP 0x0040aa2d
void fn_0040aa2d()
{
	atexit(fn_0040aa39);
}
