//	tAITBombOfficer.cpp: tAITBombOfficer, the officer that transports transporter bombs.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tPriorityPowerRequest.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0051b226
void tAITBombOfficer::vfunction5(tObject_00525081 *param_1)
{
	field_0x48 = param_1;
}

// FUNCTION: STARFLEETOP 0x0051b5cc
void tAITBombOfficer::vfunction2()
{
	// MATCH-ONLY: the request is found from its amount (4 bytes in, past the vftable pointer),
	// because a cast of this to tPriorityPowerRequest tests for null.
	reinterpret_cast<tPriorityPowerRequest *>(&field_0x4 - 1)->fn_00524109();
	if (field_0x30 > 0.0f)
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
		tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(field_0x38);
		if (ship && target)
		{
			tTransporterSystem *transporter =
				(tTransporterSystem *)((tShipSystems *)ship->field_0xad4)->vfunction88();
			int system = ((tShipSystems *)ship->field_0xad4)->vfunction79();
			if (transporter && system)
				transporter->fn_00457026(field_0x3c);
		}
	}
}
