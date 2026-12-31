// Unit:      unsorted/tAISeekingWeaponDefenseOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tObject_0042496f_member96.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00454fc9_Object.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Seeker.h"
#include "unsorted/tShuttleBaySystem.h"

extern tEntityMgr g_008e1060;
extern long g_0083bb28;

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e580; its name is not known.
// FUNCTION: STARFLEETOP 0x0051a5ad
// FUNCTION: STARFLEETOP 0x0051a5be
g_0096d858_Owner g_0096e580;

// FUNCTION: STARFLEETOP 0x0051a5d0
tAISeekingWeaponDefenseOfficer::tAISeekingWeaponDefenseOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
	// MATCH-ONLY: the members at +0x70 and +0x1b4, written by offset. The object is 0x1b8 bytes,
	// but declaring the members in tAICaptain.h lowers tAICaptain's constructor's partial score
	// (10.02% to 9.98%). HYPOTHESIS: the types; only the stores of zero are seen.
	*(int *)((char *)this + 0x70) = 0;
	*(int *)((char *)this + 0x1b4) = 0;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship)
	{
		tObject_0042496f_member96 *cloak = ship->field_0xad4->vfunction96();
		bool flag;
		if (!cloak || !cloak->vfunction102(&flag))
		{
			tObject_0042496f_weapon **weapons = ship->field_0xad4->vfunction58();
			for (int i = 0; i < 25; i++)
			{
				tObject_0042496f_weapon *weapon = weapons[i];
				if (weapon && ((weapon->field_0xf8 >= 8 && weapon->field_0xf8 <= 10) || weapon->field_0xf8 == 12))
					weapon->vfunction65(12);
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051a6a3
bool tAISeekingWeaponDefenseOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship && ship->field_0xad4->vfunction76())
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x0051a6cc
void tAISeekingWeaponDefenseOfficer::vfunction2(int *param_1, int param_2)
{
	if (!fField08 || g_0090be9c->fn_004105b4() > fField0c)
		return;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
	if (!ship)
		return;

	// HYPOTHESIS: the names of the locals: the seekers that follow the ship, those a tractor beam
	// has to take, and the damage the ones aimed at the ship would do.
	int *threats = ship->field_0x180;
	int numThreats = ship->field_0x184;
	int count = 0;
	float damage = 0.0f;
	fn_00454fc9_Object *tractor = (fn_00454fc9_Object *)ship->field_ad4->vfunction75();
	if (!tractor)
		return;
	int most = tractor->fn_00454fc9();
	for (int i = 0; i < numThreats; i++)
	{
		tEntity_Seeker *seeker = (tEntity_Seeker *)g_008e1060.mFindID(threats[i]);
		if (seeker && (seeker->fClassification & 4) && (seeker->fProperties & 2) &&
			g_008e1060.mGetDistanceFromEntities(ship, seeker) < 50.0f)
		{
			int type = *(int *)seeker->field_0x1bc;
			if (type >= 0 && type <= 7)
			{
				if (seeker->vfunction12() == fShipID)
				{
					float strength = seeker->fn_0041f042();
					damage += strength;
				}
			}
			else
			{
				count++;
				if (count > most && seeker->vfunction12() == fShipID)
				{
					float strength = *(float *)seeker->field_0x1c8;
					damage += strength;
				}
			}
		}
	}

	tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(param_2);
	if (target && count < most && g_008e1060.mGetDistanceFromEntities(ship, target) < 35.0)
	{
		tDroneRack **weapons = (tDroneRack **)target->field_ad4->vfunction57();
		for (int j = 0; j < 25; j++)
		{
			tDroneRack *rack = weapons[j];
			if (rack && rack->fWeaponType >= 0x25 && rack->fWeaponType <= 0x2f)
				count += rack->field_47c - g_0083bb28;
		}
	}

	if (ship->vfunction59() == -1 && damage >= 24.0f)
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_ad4->vfunction88();
		if (bay && bay->vfunction103()->m18)
		{
			tMinMaxFloat *charge = &bay->field_3b8;
			if ((charge->m18 - charge->m20) / (charge->m1c - charge->m20) == 1.0f)
			{
				bay->field_4c8 = 2;
				bay->fn_00450021();
			}
		}
	}

	float power = most;
	tMinMaxFloat *level = &tractor->fieldE4;
	level->vfunction4(power);
	tractor->fn_00455058(count > most ? power : count);
}

// FUNCTION: STARFLEETOP 0x0051a91b
bool tAISeekingWeaponDefenseOfficer::fn_005240fa(float amount)
{
	return tEnergyRequest::fn_005240fa(amount);
}
