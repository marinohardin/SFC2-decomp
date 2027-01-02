// Unit:      unsorted/fn_004F294C.cpp
// Functions: 0x004f294c to 0x004f294c, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

#include "unsorted/tFx_ESGLance.h"









// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004f294c
tFx_ESGLance *fn_004f294c()
{
	static tObject_0040ce21 report("blah");
	return new tFx_ESGLance;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f29a8 _$E2
