#include "unsorted/tDroneRack.h"

extern int g_00855ff0[];

// FUNCTION: STARFLEETOP 0x004dade9
float tDroneRack::vfunction79()
{
	return 1.0f - field_484[0];
}

// FUNCTION: STARFLEETOP 0x004dadf2
float tDroneRack::vfunction109()
{
	return 1.0f - field_484[1];
}

// FUNCTION: STARFLEETOP 0x004dadfb
float tDroneRack::vfunction110()
{
	return 1.0f - field_484[2];
}

// FUNCTION: STARFLEETOP 0x004dae04
float tDroneRack::vfunction111()
{
	return 1.0f - field_484[3];
}

// FUNCTION: STARFLEETOP 0x004db218
void tDroneRack::vfunction124(int param_1)
{
	field_e8 = param_1;
}

// FUNCTION: STARFLEETOP 0x004db2dc
int tDroneRack::vfunction149()
{
	return g_00855ff0[field_470];
}
