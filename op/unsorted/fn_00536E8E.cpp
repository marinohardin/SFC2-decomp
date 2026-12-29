// Unit:      unsorted/fn_00536E8E.cpp
// Functions: 0x00536e8e to 0x00536e98, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Creator_ElectricSpark.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00536ea4 is not defined in a unit yet.
void fn_00536ea4();

// HYPOTHESIS: the global creator at 0x00c32100; its name is not known.
// FUNCTION: STARFLEETOP 0x00536e8e
tETrait_Creator_ElectricSpark g_00c32100;

// FUNCTION: STARFLEETOP 0x00536e98
void fn_00536e98()
{
	atexit(fn_00536ea4);
}
