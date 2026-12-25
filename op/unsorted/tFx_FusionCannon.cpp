// Unit:      unsorted/tFx_FusionCannon.cpp

#include "unsorted/tFx_FusionCannon.h"
extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x004f46b4
tFx_FusionCannon::tFx_FusionCannon(float a)
{
	field_20 = g_0092f61c;
	field_3c = 0.0f;
	field_40 = a;
}

// FUNCTION: STARFLEETOP 0x004f46dc
void tFx_FusionCannon::vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a)
{
	vfunction5();
	field_24 = aPoint;
	field_30 = anotherPoint;
	field_3c = a;
}
