// Unit:      unsorted/fn_004F294C.cpp
// Functions: 0x004f294c to 0x004f294c, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: tFx_ESGLance has no header yet; this reduced declaration only gives the factory below
// the size 0x40 and the constructor at 0x004f242a.
class tFx_ESGLance
{
public:
	tFx_ESGLance();

	char	pad00[0x40];
};

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004f294c
tFx_ESGLance *fn_004f294c()
{
	static tObject_0040ce21 report("blah");
	return new tFx_ESGLance;
}
