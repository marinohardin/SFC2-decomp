// Unit:      unsorted/tAIRepairOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e538; its name is not known.
// FUNCTION: STARFLEETOP 0x0051a396
// FUNCTION: STARFLEETOP 0x0051a3a7
g_0096d858_Owner g_0096e538;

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

// FUNCTION: STARFLEETOP 0x0051a3fa
void tAIRepairOfficer::vfunction2(int *param_1, int param_2)
{
	if (!fField08 || g_0090be9c->fn_004105b4() > fField0c)
		return;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (!ship)
		return;
	tEngineeringOfficerSystem *engineer =
		(tEngineeringOfficerSystem *)((tShipSystems *)ship->field_0xad4)->vfunction77();
	if (engineer && engineer->field_b4 > 0.0f && !engineer->field_100[0])
	{
		// HYPOTHESIS: the damaged weapon or system with the highest value in slot 92.
		tRepairableShipSystem *best = 0;
		tBaseWeapon **weapons =
			(tBaseWeapon **)((tShipSystems *)ship->field_0xad4)->vfunction58();
		for (int i = 0; i < 25; i++)
		{
			if (weapons[i] && weapons[i]->vfunction56() < weapons[i]->vfunction58())
			{
				if (!best || weapons[i]->vfunction93() > best->vfunction93())
					best = weapons[i];
			}
		}
		tIndividualShipSystem **systems =
			(tIndividualShipSystem **)((tShipSystems *)ship->field_0xad4)->vfunction57();
		for (int j = 0; j < 74; j++)
		{
			if (systems[j] && systems[j]->vfunction56() < systems[j]->vfunction58())
			{
				tRepairableShipSystem *system =
					dynamic_cast<tRepairableShipSystem *>(systems[j]);
				if (best && system && system->vfunction93() > best->vfunction93())
					best = system;
			}
		}
		if (best && best->vfunction93() != 0)
			engineer->fn_0043b86a(best);
	}
}
