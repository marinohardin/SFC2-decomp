// Unit:      unsorted/tFx_Drone.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_Drone.h"

// FUNCTION: STARFLEETOP 0x004ef160
// FUNCTION: STARFLEETOP 0x004ef17c
tFx_Drone::~tFx_Drone()
{
	if (field_350)
		field_350->vfunction1();
}

// FUNCTION: STARFLEETOP 0x005040b7
void tFx_Drone::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
}
