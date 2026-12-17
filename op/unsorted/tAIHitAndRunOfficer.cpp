// Unit:      unsorted/tAIHitAndRunOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x005183e6
float tAIHitAndRunOfficer::vfunction3_for_tExtraEnergyRequest()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	// HYPOTHESIS: 0x13 is a kind of ship that asks for no power here.
	if (ship->field_0x870 == 0x13)
		return 0.0f;
	return field_0x2c;
}

// FUNCTION: STARFLEETOP 0x0051840c
bool tAIHitAndRunOfficer::fn_005240fa(float amount)
{
	tEnergyRequest::fn_005240fa(amount);
	field_0x35++;
	bool more = field_0x35 < field_0x34;
	return more;
}
