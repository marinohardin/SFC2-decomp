// Unit:      unsorted/tAITransportOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"

extern tEntityMgr g_008e1060;

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e738; its name is not known.
// FUNCTION: STARFLEETOP 0x0051bc32
// FUNCTION: STARFLEETOP 0x0051bc43
g_0096d858_Owner g_0096e738;

// FUNCTION: STARFLEETOP 0x0051bc55
tAITransportOfficer::tAITransportOfficer(int aShipID)
	: tAIOfficer(aShipID), field_0x14(0.0f), field_0x18(1), field_0x1c(true), field_0x1d(true),
	  field_0x20(0.0f)
{
}

// FUNCTION: STARFLEETOP 0x0051bc86 ??_GtAITransportOfficer@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0051bca2
bool tAITransportOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	// HYPOTHESIS: the object at 0xad4 is the ship's tShipSystems, whose slot 88 is at +0x15c.
	if (ship && ((tShipSystems *)ship->field_0xad4)->vfunction88())
		return true;
	return false;
}
