#include "unsorted/tAntiDroneRack.h"

extern unsigned char g_00855ae8[];

// FUNCTION: STARFLEETOP 0x004d8ea1
void tAntiDroneRack::vfunction102()
{
	if (field_478 > vfunction106() * field_490)
		field_478 = vfunction106() * field_490;
}

// FUNCTION: STARFLEETOP 0x004d8f59
float tAntiDroneRack::vfunction118(unsigned char param_1)
{
	if (param_1 >= 4)
		return 0.0f;
	return g_00855ae8[param_1];
}
