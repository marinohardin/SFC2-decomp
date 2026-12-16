// Unit:      unsorted/fn_00504000.cpp
// Functions: 0x00504078 to 0x00504086, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tProbeHead.h"

// FUNCTION: STARFLEETOP 0x0050407f
float tProbeHead::vfunction7()
{
	return 6.0f;
}

// FUNCTION: STARFLEETOP 0x00504086
void *tProbeHead::vfunction8()
{
	// HYPOTHESIS: the owner's point at +0x20, past tFx_Base's 0x20 bytes.
	return (char*) m3c + 0x20;
}
