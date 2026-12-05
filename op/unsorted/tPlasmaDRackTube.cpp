//	tPlasmaDRackTube.cpp: tPlasmaDRackTube, the plasma-D rack.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tPlasmaDRackTube.h"

// HYPOTHESIS: caps the count at +0x478 at the bank count times the int at +0x494.
// MATCH-ONLY: +0x478 lies in tPlasmaLauncher's unnamed padding, and +0x494 is declared there
// as a float although this function multiplies it as an int.
// FUNCTION: STARFLEETOP 0x004e9cfd
void tPlasmaDRackTube::vfunction102()
{
	if (*(int *)&pad471[0x478 - 0x471] > vfunction106() * *(int *)&field_494)
		*(int *)&pad471[0x478 - 0x471] = vfunction106() * *(int *)&field_494;
}

// FUNCTION: STARFLEETOP 0x004e9d8f
float tPlasmaDRackTube::vfunction118(unsigned char param_1)
{
	if (param_1 >= 70)
		return 0.0f;
	return 8.0f;
}
