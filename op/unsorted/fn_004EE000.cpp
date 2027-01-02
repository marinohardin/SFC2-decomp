// Unit:      unsorted/fn_004EE000.cpp
// Functions: 0x004ee92f to 0x004ee92f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

#include "unsorted/tFx_Disruptor.h"









// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004ee92f
tFx_Disruptor *fn_004ee92f()
{
	static tObject_0040ce21 report("Go straight to Hell");
	return new tFx_Disruptor;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ee98b _$E2
