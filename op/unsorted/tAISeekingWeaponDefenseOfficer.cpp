// Unit:      unsorted/tAISeekingWeaponDefenseOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0051a6a3
bool tAISeekingWeaponDefenseOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship && ship->field_0xad4->vfunction76())
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x0051a91b
bool tAISeekingWeaponDefenseOfficer::fn_005240fa(float amount)
{
	return tEnergyRequest::fn_005240fa(amount);
}
