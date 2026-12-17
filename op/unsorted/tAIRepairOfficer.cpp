// Unit:      unsorted/tAIRepairOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0051a3b9
tAIRepairOfficer::tAIRepairOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
}

// FUNCTION: STARFLEETOP 0x0051a3d1
bool tAIRepairOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship && ship->field_0xad4->vfunction77())
		return true;
	return false;
}
