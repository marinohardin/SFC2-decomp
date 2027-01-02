// Unit:      unsorted/fn_00500F26.cpp
// Functions: 0x00500f26 to 0x00500f26, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tFx_Photon.h"

// HYPOTHESIS: a factory that builds the effect and, once, a report object, as 0x004f66d9 does.
// FUNCTION: STARFLEETOP 0x00500f26
tFx_Photon *fn_00500f26()
{
	static tObject_0040ce21 report("Sam Itches?");
	return new tFx_Photon;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00500f85 _$E2
