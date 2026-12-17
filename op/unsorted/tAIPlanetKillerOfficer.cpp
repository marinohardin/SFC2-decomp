// Unit:      unsorted/tAIPlanetKillerOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0051a1d5
tAIPlanetKillerOfficer::tAIPlanetKillerOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
}

// FUNCTION: STARFLEETOP 0x0051a361
bool tAIPlanetKillerOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	// HYPOTHESIS: 0xf is the kind of ship that is a planet killer.
	if (ship && ship->field_0x870 == 0xf)
		return true;
	return false;
}
