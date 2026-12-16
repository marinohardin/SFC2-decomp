// Unit:      unsorted/tFx_Drone.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_Drone.h"

tObject_00413a8d_arg *fn_0042f39a(const char *aName);
void fn_004ef881();	// HYPOTHESIS: the signature (called with no arguments, its result unused)
extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x004ef0bd
tFx_Drone::tFx_Drone(int a)
{
	field_350 = fn_0042f39a("assets/models/missile/missile.mod");
	fn_004ef881();
	field_348 = -1;
	field_0e = 1;
	field_3c = true;
	field_3d = true;
	field_34c = g_0092f61c;
	switch (a)
	{
	case 0:
		field_44 = 0;
		break;
	case 1:
		field_44 = 2;
		break;
	case 3:
		field_44 = 4;
		break;
	case 5:
		field_44 = 3;
		break;
	case 2:
		field_44 = 1;
		break;
	default:
		field_44 = 1;
		break;
	}
}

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
