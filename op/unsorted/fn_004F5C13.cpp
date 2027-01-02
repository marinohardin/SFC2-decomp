// Unit:      unsorted/fn_004F5C13.cpp
// Functions: 0x004f5c13 to 0x004f5c13, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tFx_HeavyPhaser.h"

// HYPOTHESIS: a factory that builds the effect and, once, a report object, as 0x004f66d9 does.
// FUNCTION: STARFLEETOP 0x004f5c13
tFx_HeavyPhaser *fn_004f5c13(tPoint3 p, tPoint3 p2)
{
	static tObject_0040ce21 report("Post no bills");
	return new tFx_HeavyPhaser(p, p2);
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f5c77 _$E2
