// Unit:      unsorted/fn_0049A866.cpp
// Functions: 0x0049a6ff to 0x0049a866, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

extern const float g_007a0af8;

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a static object.
// FUNCTION: STARFLEETOP 0x0049a6ff
void fn_0049a6ff()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0049a710
tMatrix gMatrix_00917730;

// HYPOTHESIS: the ISC reticles' radius on the screen, at most 64.
// FUNCTION: STARFLEETOP 0x0049a85b
float g_00917728 = g_007a0af8;
