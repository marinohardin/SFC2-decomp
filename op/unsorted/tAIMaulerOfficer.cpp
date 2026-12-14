// Unit:      unsorted/tAIMaulerOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIMaulerOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00512a03
tAIMaulerOfficer::tAIMaulerOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x20)
{
}

// FUNCTION: STARFLEETOP 0x00512a28
int tAIMaulerOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(field_0x30);
	if (!ship || ship->fn_00419c87())
		return 0;
	return tAIWeaponOfficer::vfunction6_for_tAIOfficer(param_1, param_2, param_3);
}

// FUNCTION: STARFLEETOP 0x00512b2c
bool tAIMaulerOfficer::vfunction10_for_tAIOfficer(int *param_1)
{
	if (fn_00512b45() != 0.0f)
		return true;
	return false;
}
