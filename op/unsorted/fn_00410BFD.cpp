// Unit:      unsorted/fn_00410BFD.cpp
// Functions: 0x00410bfd to 0x00410c3c, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/entity/entity_physical.h"

// The class, on its base tEntity_Astral (whose destructor is 0x00410c58, with an inline
// constructor), is in unsorted/tEntity_Astral_Sun.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Astral_Sun.h"













// FUNCTION: STARFLEETOP 0x00410bfd
tEntity_Astral_Sun::tEntity_Astral_Sun()
{
	field_0x1c8 = 0.0;
	fProperties |= 0xb;
	fClassification |= 0x10;
	field_0x1c0 = 0.0;
	field_0x1b4 = field_0x1b8 = 0x7d000;
}

// FUNCTION: STARFLEETOP 0x00410c38
int tEntity_Astral_Sun::vfunction18()
{
	return 0x16;
}
