// Unit:      unsorted/tAIPlanetKillerOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kAdjustSpeed.h"	// before tEntity.h: tNetMsg is a struct
#include "unsorted/tNetMsg_kMoveInDirection.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_008f5170.h"
#include "unsorted/fn_004255b5_class.h"
#include "unsorted/tObject_0096eca8.h"

extern tEntityMgr g_008e1060;

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e4f0; its name is not known.
// FUNCTION: STARFLEETOP 0x0051a1b2
// FUNCTION: STARFLEETOP 0x0051a1c3
g_0096d858_Owner g_0096e4f0;

// FUNCTION: STARFLEETOP 0x0051a1d5
tAIPlanetKillerOfficer::tAIPlanetKillerOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
}

// HYPOTHESIS: the planet killer damages every entity within its radius plus 9 whose direction lies
// within 0xe4 of straight ahead (0x2000 is a full turn); some entities also make it change its
// speed and turn. 0x870 and 0x944 are taken as tEntityShip's members, so the entity as a ship.
// FUNCTION: STARFLEETOP 0x0051a1ed
void tAIPlanetKillerOfficer::vfunction2(int *param_1, int param_2)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
	if (param_2 != -1)
	{
		if (g_008e1060.fn_0042496f(param_2) && ship)
		{
			// HYPOTHESIS: the result of 0x004255b5 is a vector of entity pointers.
			std::vector<tPhysicalEntity *> *list = (std::vector<tPhysicalEntity *> *)
				gObject_008f5170.fn_004255b5(
					((tObject_0042496f *)ship)->fn_00422cba(), ship->vfunction14() + 9.0f);
			for (unsigned int i = 0; i < list->size(); i++)
			{
				tEntityShip *entity = (tEntityShip *)g_008e1060.fn_004249c0((*list)[i]);
				if (!entity || entity == ship)
					continue;
				int id = entity->fID;
				short angle = gObject_0096eca8.fn_00528ed7(fShipID, id);
				if (angle > 0xe4 && angle < 0x2000 - 0xe4)
					continue;
				if (entity->field_944 <= 3 && entity->field_870 != 0xf)
				{
					ship->vfunction17();
					tNetMsg_kAdjustSpeed speed;
					speed.field_0x4 = -1.0f;
					gNetControl.mQueueMsg(&speed, tNetMsg::kAdjustSpeedAbs, fShipID, 300.0);
					tNetMsg_kMoveInDirection turn;
					turn.field_0x4 = ship->field_0x90;
					((tEntityShip *)g_008e1060.fn_0042496f(fShipID))->fn_00414bfa(&turn);
					ship->fn_004102d9(1, 0, 0, 0, 0);
				}
				entity->vfunction27(fShipID, 0, 5000, 0, 0);
			}
		}
	}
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
