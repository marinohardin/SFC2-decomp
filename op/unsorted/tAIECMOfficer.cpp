// Unit:      unsorted/tAIECMOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0051536e
bool tAIECMOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship && ship->field_0xad4->vfunction85())
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x005159ba
float tAIECMOfficer::vfunction6_for_tExtraEnergyRequest()
{
	return field_0x1c;
}

// FUNCTION: STARFLEETOP 0x00518603
float tAIECMOfficer::vfunction3_for_tExtraEnergyRequest()
{
	return field_0x20;
}
