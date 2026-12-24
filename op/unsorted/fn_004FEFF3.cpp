// Unit:      unsorted/fn_004FEFF3.cpp
// Functions: 0x004feff3 to 0x004feff3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

#include "unsorted/tFx_NatExplosion.h"
// The class is in unsorted/tFx_NatExplosion.h; empty lines keep the line numbers.








// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004feff3
tFx_NatExplosion *fn_004feff3()
{
	static tObject_0040ce21 report("Oh my, what will we do");
	return new tFx_NatExplosion;
}
