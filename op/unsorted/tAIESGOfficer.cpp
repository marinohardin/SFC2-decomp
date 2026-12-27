//	tAIESGOfficer.cpp: tAIESGOfficer, the ship captain's ESG officer.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00454fc9_Object.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Seeker.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tESG2.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern double g_0090bef0;

// HYPOTHESIS: a named constant, not a literal, as in tAIDisruptorOfficer.cpp. The name is its
// address.
const float g_007af768 = 0.1875f;


// HYPOTHESIS: derives from tAIWeaponOfficer (0x005120b5 reads its entry count and its four
// objects at 0x188). The meaning of the members from 0x400 on is not known.
class tAIESGOfficer : public tAIWeaponOfficer
{
public:
	tAIESGOfficer(int aPowerParam, int aOfficerParam);
	// HYPOTHESIS: the officer's own form of tAIWeaponOfficer's vfunction2_for_tAIOfficer.
	void fn_00511c45(int *param_1, int param_2);
	virtual void vfunction13(int *param_1, int param_2);
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3);
	// HYPOTHESIS: a member; returns a float that its callers discard.
	float fn_00512172();
	// MATCH-ONLY: an inline store that takes the double by value; the original reads the clock
	// again for the store, which a plain assignment does not give. Its real form is not known.
	void set_0x404(double aTime) { field_0x404 = (float)aTime; }
	// HYPOTHESIS: the name is the analysis's slot, as on the other weapon officers.
	int vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3);

	float field_0x400;              // +0x400
	float field_0x404;              // +0x404, HYPOTHESIS: the time of the last update
	float field_0x408[4];           // +0x408
	float field_0x418;              // +0x418
	float field_0x41c;              // +0x41c
};

// FUNCTION: STARFLEETOP 0x00511bd0
tAIESGOfficer::tAIESGOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x1e)
{
	int i;
	for (i = 0; i < 4; i++)
		field_0x408[i] = 0.0f;
	for (i = 0; i < fNumEntries; i++)
	{
		if (fEntries[i].fWeapon)
			fEntries[i].fWeapon->vfunction153(1);
	}
}

// HYPOTHESIS: the meaning and the names of the locals. Hands the amount kept for the selector to
// the ship's systems, adds up what the seekers and small ships near the ship would do, and
// fires a weapon when there are enough of them or one is close to touching.
// FUNCTION: STARFLEETOP 0x00511c45
void tAIESGOfficer::fn_00511c45(int *param_1, int param_2)
{
	float power = fn_00524109();
	vfunction3_for_tPriorityPowerRequest(param_1, param_2, power);
	bool touching = false;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
	if (!ship)
		return;

	if (field_0x408[param_1[1] * 4 + param_1[2]] < 0.01)
		((tShipSystems *)ship->field_ad4)->vfunction127(0.0f);
	else if (field_0x408[param_1[1] * 4 + param_1[2]] < 0.5)
		((tShipSystems *)ship->field_ad4)->vfunction127(0.5f);
	else
		((tShipSystems *)ship->field_ad4)->vfunction127(field_0x408[param_1[1] * 4 + param_1[2]]);

	if (fField10)
		fField10->fn_00525270(fShipID);

	int most = 0;
	fn_00454fc9_Object *tractor = (fn_00454fc9_Object *)ship->field_ad4->vfunction75();
	if (tractor)
		most = tractor->fn_00454fc9();
	if (((tShipSystems *)ship->field_ad4)->vfunction131()->m18 < 2.0f)
		return;

	// HYPOTHESIS: the entries' weapons are tESG2 objects: slots 148, 153 and 155 are its own.
	int strength = 0;
	float radius = 0.0f;
	int i;
	for (i = 0; i < fNumEntries; i++)
	{
		tESG2 *weapon = (tESG2 *)fEntries[i].fWeapon;
		if (weapon)
		{
			strength += weapon->vfunction156();
			if (weapon->vfunction134() && radius < 0.1)
				radius = weapon->vfunction154();
		}
	}

	int needed = (int)(((tCRandomSequence *)g_0090be9c)->mGetRandomDouble() * 3.5 + (most + 2));
	int *threats = ship->field_0x180;
	int team = ship->fTeam;
	int numThreats = ship->field_0x184;
	int count = 0;
	int damage = 0;
	int nearDamage = 0;
	for (i = 0; i < numThreats; i++)
	{
		tEntity_Seeker *threat = (tEntity_Seeker *)g_008e1060.mFindID(threats[i]);
		tEntityShip *other = (tEntityShip *)g_008e1060.fn_0042496f(threats[i]);
		if (threat && ((threat->fClassification & 4) || other))
		{
			float distance = g_008e1060.mGetDistanceFromEntities(ship, threat);
			if (!gObject_0090be60->fn_00427623(threats[i], team) && (threat->fProperties & 2))
			{
				gObject_0096eca8.fn_0052944d(0.0f, param_1);
				float time = gObject_0096eca8.fn_0052954f(0.0f, 0.0f, param_1);
				if (!other)
				{
					int type = *(int *)threat->field_0x1bc;
					if (type != 0xf && type != 0x10 && type != 0x15 && type != 0x16 && type != 0x12)
					{
						int value = threat->vfunction23() >> 6;
						if (time < 1.0)
						{
							damage += value;
							count++;
						}
						if (time < g_007af768)
							nearDamage += value;
					}
				}
				else if (other->fn_00419c87() && distance < radius)
				{
					damage += other->vfunction23() >> 7;
					count++;
				}
				else
				{
					float left = time - g_007af768;
					if (left >= 0.0 && left < 0.1)
						touching = true;
				}
			}
		}
	}

	int excess = damage;
	if (!touching)
	{
		if (ship->vfunction59() != -1)
			return;
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_ad4->vfunction88();
		if (bay && bay->vfunction103()->m18)
		{
			// MATCH-ONLY: one of the reads goes through the bay, not the pointer; with all four
			// through the pointer the compiler swaps the registers of the bay and the excess.
			tMinMaxFloat *charge = &bay->field_3b8;
			if ((charge->m18 - bay->field_3b8.m20) / (charge->m1c - charge->m20) == 1.0f)
				return;
		}
	}

	int spare;
	if (strength == 0)
	{
		excess -= nearDamage;
		spare = 0;
	}
	else
	{
		int used = nearDamage;
		spare = strength - used;
		if (spare < 0)
		{
			used = strength;
			spare = 0;
		}
		excess -= used;
	}

	if (touching || (count >= needed && excess > spare))
	{
		for (i = 0; i < fNumEntries; i++)
		{
			tESG2 *weapon = (tESG2 *)fEntries[i].fWeapon;
			if (weapon && weapon->vfunction134())
			{
				weapon->vfunction149(threats[0], 0);
				break;
			}
		}
	}
	((tShipSystems *)ship->field_ad4)->vfunction160(strength && strength > nearDamage ? 0 : 1);
}

// FUNCTION: STARFLEETOP 0x0051208a
// HYPOTHESIS: the meaning; the name is the analysis's slot number. Passes the amount at 0x400
// to the power object.
void tAIESGOfficer::vfunction13(int *param_1, int param_2)
{
	fn_00512172();
	field_0x8->fn_005238d7(1, field_0x400, 0, field_0xc, param_1);
}

// FUNCTION: STARFLEETOP 0x005120b5
float tAIESGOfficer::vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3)
{
	float ratio = 1.0f;
	fn_00512172();
	if (field_0x418 == 0.0f)
		return param_3;

	if (field_0x41c > 0.0f)
	{
		if (param_3 > field_0x41c)
		{
			field_0x408[param_1[1] * 4 + param_1[2]] = field_0x400;
		}
		else
		{
			ratio = param_3 / field_0x418;
			field_0x408[param_1[1] * 4 + param_1[2]] = ratio;
			ratio /= field_0x400;
		}
	}

	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
		obj->field_0x24[i] = ratio;
	return ratio;
}

// FUNCTION: STARFLEETOP 0x00512172
// HYPOTHESIS: the meaning. Once per time step, raises the amount at 0x400 to the ship's missing
// fraction (slot 132 over slot 134) and clears it when nothing is missing.
float tAIESGOfficer::fn_00512172()
{
	double now = g_0090bef0;
	if (field_0x404 != now)
	{
		set_0x404(g_0090bef0);
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
		field_0x418 = ((tShipSystems *)ship->field_0xad4)->vfunction134();
		float missing = 1.0 - ((tShipSystems *)ship->field_0xad4)->vfunction132() / field_0x418;
		if (missing == 0.0f)
		{
			if (field_0x400 != 0.0f)
				field_0x400 = 0.0f;
		}
		else if (field_0x400 < missing)
			field_0x400 = missing;
		field_0x41c = field_0x418 * field_0x400;
	}
	return field_0x400;
}

// FUNCTION: STARFLEETOP 0x00512228
int tAIESGOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	if (param_2)
		return tAIWeaponOfficer::vfunction6_for_tAIOfficer(param_1, param_2, param_3);
	return 0;
}
