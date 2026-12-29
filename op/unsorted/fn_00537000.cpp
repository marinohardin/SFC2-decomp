// Unit:      unsorted/fn_00537000.cpp
// Functions: 0x00537087 to 0x00537091, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Creator_Explosion.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0053709d is not defined in a unit yet.
void fn_0053709d();

// HYPOTHESIS: the global creator at 0x00c32160; its name is not known.
// FUNCTION: STARFLEETOP 0x00537087
tETrait_Creator_Explosion g_00c32160;

// FUNCTION: STARFLEETOP 0x00537091
void fn_00537091()
{
	atexit(fn_0053709d);
}
