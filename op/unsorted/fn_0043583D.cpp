// Unit:      unsorted/fn_0043583D.cpp
// Functions: 0x0043583d to 0x0043590b, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tChannelGroupManagerPart.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00435899 is not defined in a unit yet.
void fn_00435899();

// FUNCTION: STARFLEETOP 0x0043588d
void fn_0043588d()
{
	atexit(fn_00435899);
}

// HYPOTHESIS: the global tChannelGroupManagerPart at 0x00903b40; its name is not known.
// FUNCTION: STARFLEETOP 0x004358cc
// FUNCTION: STARFLEETOP 0x004358c2
tChannelGroupManagerPart g_00903b40;
