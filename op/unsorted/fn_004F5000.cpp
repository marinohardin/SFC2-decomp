// Unit:      unsorted/fn_004F5000.cpp
// Functions: 0x004f5490 to 0x004f5490, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: tFx_HeavyDisruptor has no header yet; this reduced declaration only gives the factory below
// the size 0x3c and the constructor at 0x004f4d5a.
class tFx_HeavyDisruptor
{
public:
	tFx_HeavyDisruptor();

	char	pad00[0x3c];
};

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004f5490
tFx_HeavyDisruptor *fn_004f5490()
{
	static tObject_0040ce21 report("Whatchu talkin' about Willis?");
	return new tFx_HeavyDisruptor;
}
