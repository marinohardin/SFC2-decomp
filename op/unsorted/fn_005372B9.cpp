// Unit:      unsorted/fn_005372B9.cpp
// Functions: 0x005372b9 to 0x005372c3, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Creator_Explosion_Debris.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x005372cf is not defined in a unit yet.
void fn_005372cf();

// HYPOTHESIS: the global creator at 0x00c321b0; its name is not known.
// FUNCTION: STARFLEETOP 0x005372b9
tETrait_Creator_Explosion_Debris g_00c321b0;

// FUNCTION: STARFLEETOP 0x005372c3
void fn_005372c3()
{
	atexit(fn_005372cf);
}
