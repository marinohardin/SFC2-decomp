// Unit:      unsorted/fn_004F7000.cpp
// Functions: 0x004f7799 to 0x004f77f6, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

#include "unsorted/tFx_Hellbore.h"
// The class is in unsorted/tFx_Hellbore.h; empty lines keep the line numbers.








// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004f7799
tFx_Hellbore *fn_004f7799()
{
	static tObject_0040ce21 report("Go straight to Hell");
	return new tFx_Hellbore;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f77f5 _$E2

// HYPOTHESIS: the flag is a byte; nothing names it yet.
extern char g_00934868;

// FUNCTION: STARFLEETOP 0x004f77f6
void fn_004f77f6()
{
	g_00934868 = 1;
}
