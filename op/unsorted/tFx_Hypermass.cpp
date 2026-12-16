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

// FUNCTION: STARFLEETOP 0x004f823d
void tFx_Hypermass::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
	// The difference is computed and never used (the original's call stays in the bytes).
	tPoint3 d = field_2c - field_20;
	field_14 = field_20 + tPoint3(0.0f, 0.0f, -32.0f);
	field_10 = 32.0f;
}
