// Unit:      unsorted/tGauge_004C3F72.cpp
// Functions: 0x004c3f72 to 0x004c3f8e, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGauge.h"

// The symbol table names 0x004c3f8e tVertGauge::~tVertGauge. HYPOTHESIS: tVertGauge's
// destructor was folded with this one, which 0x004c3f72 calls.
// FUNCTION: STARFLEETOP 0x004c3f72
// FUNCTION: STARFLEETOP 0x004c3f8e
tGauge::~tGauge()
{
	fn_006849d0(0);
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c4c9c ??_EtGauge@@WGE@AEPAXI@Z
