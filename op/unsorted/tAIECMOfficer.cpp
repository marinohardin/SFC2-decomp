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

// FUNCTION: STARFLEETOP 0x005158f0
bool tAIECMOfficer::fn_005240fa(float amount)
{
	tEnergyRequest::fn_005240fa(amount);
	++field_0x24;
	if (field_0x24 < field_0x25)
	{
		field_0x20 = field_0x2c[field_0x24].field_0x0;
		field_0x1c = field_0x2c[field_0x24].field_0x4;
		return true;
	}
	field_0x20 = 0.0f;
	field_0x1c = 0.0f;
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
