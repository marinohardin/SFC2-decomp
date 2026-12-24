// Unit:      unsorted/tFx_Tractor.cpp
// Functions: 0x00507020 to 0x005070fe, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Tractor.h"

extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
// MATCH-ONLY: throw() keeps the constructor without an exception frame, as in the original.
void fn_00507018() throw();

// FUNCTION: STARFLEETOP 0x00507020
tFx_Tractor::tFx_Tractor()
{
	field_0e = 1;
	fn_00507018();
	field_20 = g_0092f61c;
	field_24.mSet(0.0f, 0.0f, 0.0f);
	field_30.mSet(0.0f, 0.0f, 0.0f);
	field_3c = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00507066
void tFx_Tractor::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_24 = p;
	field_30 = p2;
	field_3c = a;
	tPoint3 d = field_30 - field_24;
	field_10 = d.mLength() * 0.5f;
	field_14 = (field_24 + field_30) * 0.5f;
}
