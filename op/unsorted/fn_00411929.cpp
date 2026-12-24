// Unit:      unsorted/fn_00411929.cpp
// Functions: 0x00411929 to 0x00411951, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_Astral_Pulsar.h"

tFx_Pulsar *fn_005053ec();

// FUNCTION: STARFLEETOP 0x00411951
tEntity_Astral_Pulsar::tEntity_Astral_Pulsar()
	: field_0x1bc(fn_005053ec())
{
	fProperties |= 1;
}
