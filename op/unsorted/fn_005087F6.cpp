// Unit:      unsorted/fn_005087F6.cpp
// Functions: 0x005087f6 to 0x005087f6, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

#include "unsorted/tFx_TRBeam.h"









// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x005087f6
tFx_TRBeam *fn_005087f6()
{
	static tObject_0040ce21 report("insert comment here");
	return new tFx_TRBeam;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00508852 _$E2
