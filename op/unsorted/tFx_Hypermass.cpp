// Unit:      unsorted/tFx_Hypermass.cpp
// Functions: 0x004f81e2 to 0x004f82c6, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Hypermass.h"

// FUNCTION: STARFLEETOP 0x004f81e2
tFx_Hypermass::tFx_Hypermass()
{
	field_0e = 1;
	fn_004f819c();
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c.mSet(0.0f, 0.0f, 0.0f);
	field_38 = 0.0f;
}
