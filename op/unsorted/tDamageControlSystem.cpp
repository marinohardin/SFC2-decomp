// Unit:      unsorted/tDamageControlSystem.cpp
// Functions: 0x00438de6 to 0x004390fa, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDamageControlSystem.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/tShipSystems.h"

// HYPOTHESIS: field_2c is the ship's tShipSystems, as in 0x00438cea, and its slots 58 to 62
// return repairable systems or null.

// FUNCTION: STARFLEETOP 0x00438de6
void tDamageControlSystem::vfunction39(float param_1)
{
	fn_00438cea(param_1);

	tRepairableShipSystem* systems[5];
	systems[0] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction61();
	systems[1] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction59();
	systems[2] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction60();
	systems[3] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction62();
	systems[4] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction63();

	bool repairing = false;
	bool damaged = false;
	bool first = true;
	for (int i = 0; i < 5; i++)
	{
		if (systems[i])
		{
			if (systems[i]->vfunction97())
				repairing = true;
			if (systems[i]->vfunction58() != systems[i]->vfunction56())
				damaged = true;
			float amount = param_1 * 3.2f;
			if (field_81 && repairing == true && first == true && param_1 != 0.0f)
			{
				// MATCH-ONLY: a second local; assigned to amount directly, the product is
				// computed after first is cleared.
				float boosted = param_1 * 32.0f;
				first = false;
				amount = boosted;
			}
			if (repairing)
				systems[i]->vfunction90(amount, 1);
			field_84 -= param_1;
			if (field_84 < 0.0f)
			{
				field_81 = false;
				field_84 = 0.0f;
			}
		}
	}
	if (repairing != true && damaged)
		fn_0043901c();
}

// FUNCTION: STARFLEETOP 0x00438f3f
float tDamageControlSystem::fn_00438f3f()
{
	if (field_81)
		return (3.0f - field_84) * 0.33333334f;
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x00438f62
void tDamageControlSystem::fn_00438f62()
{
	field_84 = 3.0f;
	field_81 = true;
}

// FUNCTION: STARFLEETOP 0x00438f74
bool tDamageControlSystem::fn_00438f74()
{
	bool damaged = false;
	tRepairableShipSystem* systems[5];
	systems[0] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction61();
	systems[1] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction59();
	systems[2] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction60();
	systems[3] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction62();
	systems[4] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction63();
	for (int i = 0; i < 5; i++)
	{
		if (systems[i])
		{
			if (systems[i]->vfunction58() != systems[i]->vfunction56())
				damaged = true;
		}
	}
	if (!field_81 && damaged == true)
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x0043901c
void tDamageControlSystem::fn_0043901c()
{
	if (!field_2c)
		return;

	tRepairableShipSystem* systems[5];
	systems[0] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction61();
	systems[1] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction59();
	systems[2] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction60();
	systems[3] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction62();
	systems[4] = (tRepairableShipSystem*)((tShipSystems*)field_2c)->vfunction63();

	int weights[5];
	int total = 0;
	int i;
	for (i = 0; i < 5; i++)
	{
		if (systems[i])
		{
			weights[i] = systems[i]->vfunction86(0);
			total += weights[i];
		}
		else
			weights[i] = 0;
	}

	// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
	int pick = ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger(total);
	for (i = 0; i < 5; i++)
	{
		if (pick < weights[i])
			break;
		pick -= weights[i];
	}
	if (systems[i])
		systems[i]->vfunction91(1, 0);
}

// FUNCTION: STARFLEETOP 0x004390fa
float tDamageControlSystem::vfunction74(float param_1, float param_2)
{
	if (param_2 > 0.0f)
		vfunction73(1.0f, param_2);
	return param_1;
}
