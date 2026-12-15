// Unit:      unsorted/fn_005087F6.cpp
// Functions: 0x005087f6 to 0x005087f6, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: tFx_TRBeam has no header yet; this reduced declaration only gives the factory below
// the size 0x4c and the constructor at 0x00508115.
class tFx_TRBeam
{
public:
	tFx_TRBeam();

	char	pad00[0x4c];
};

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x005087f6
tFx_TRBeam *fn_005087f6()
{
	static tObject_0040ce21 report("insert comment here");
	return new tFx_TRBeam;
}
