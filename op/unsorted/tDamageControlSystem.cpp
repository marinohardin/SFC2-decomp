// Unit:      unsorted/tDamageControlSystem.cpp
// Functions: 0x00438de6 to 0x004390fa, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDamageControlSystem.h"

// FUNCTION: STARFLEETOP 0x00438f3f
float tDamageControlSystem::fn_00438f3f()
{
	if (field_81)
		return (3.0f - field_84) * 0.33333334f;
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x00438f62
void tDamageControlSystem::fn_00438f62()
{
	field_84 = 3.0f;
	field_81 = true;
}

// FUNCTION: STARFLEETOP 0x004390fa
float tDamageControlSystem::vfunction74(float param_1, float param_2)
{
	if (param_2 > 0.0f)
		vfunction73(1.0f, param_2);
	return param_1;
}
