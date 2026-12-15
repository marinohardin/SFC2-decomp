// Unit:      unsorted/fn_004FD000.cpp
// Functions: 0x004fd339 to 0x004fd339, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: tFx_Mauler has no header yet; this reduced declaration only gives the factory below
// the size 0x3c and the constructor at 0x004fcc33.
class tFx_Mauler
{
public:
	tFx_Mauler();

	char	pad00[0x3c];
};

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004fd339
tFx_Mauler *fn_004fd339()
{
	static tObject_0040ce21 report("To be, or not to be");
	return new tFx_Mauler;
}
