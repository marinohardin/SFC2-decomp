// Unit:      unsorted/fn_0042F1C9.cpp
// Functions: 0x0042f1c9 to 0x0042f230, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSphere.h"

// HYPOTHESIS: the sphere every sun draws (unsorted/tSphere.h). Its atexit registration is
// fn_0042f1ff below.
// FUNCTION: STARFLEETOP 0x0042f1c9
tSphere g_008f5890;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit call for a global; neither the global nor its class is identified.
void fn_0042f20b();

// FUNCTION: STARFLEETOP 0x0042f1ff
void fn_0042f1ff()
{
	atexit(fn_0042f20b);
}
