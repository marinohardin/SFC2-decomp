// Unit:      unsorted/tAIFusionOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIESGLanceOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x005123a2
int tAIESGLanceOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(field_0x30);
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (!target || (target->fn_00419c87() && ship->field_0x874 != 1 && !((tEntityShip *)ship)->fn_00419c87()))
		return 0;
	return tAIWeaponOfficer::vfunction6_for_tAIOfficer(param_1, param_2, param_3);
}
