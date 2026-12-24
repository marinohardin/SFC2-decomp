// Unit:      unsorted/tFx_Tractor.cpp
// Functions: 0x00507020 to 0x005070fe, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Tractor.h"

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
