// Unit:      unsorted/fn_004FEFF3.cpp
// Functions: 0x004feff3 to 0x004feff3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: tFx_NatExplosion has no header yet; this reduced declaration only gives the factory below
// the size 0x30 and the constructor at 0x004fed50.
class tFx_NatExplosion
{
public:
	tFx_NatExplosion();

	char	pad00[0x30];
};

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004feff3
tFx_NatExplosion *fn_004feff3()
{
	static tObject_0040ce21 report("Oh my, what will we do");
	return new tFx_NatExplosion;
}
