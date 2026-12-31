// Unit:      unsorted/tAICloakOfficer.cpp
// Functions: 0x00514ad8 to 0x00514c16, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)


#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e1d0; its name is not known.
// FUNCTION: STARFLEETOP 0x00514ab5
// FUNCTION: STARFLEETOP 0x00514ac6
g_0096d858_Owner g_0096e1d0;

// MATCH-ONLY: the original calls 0x004382e3 without loading ecx, as a static member, while the
// function is claimed as an ordinary one that does not use this.
inline float fn_004382e3_call()
{
	union
	{
		float (tCloakSystem::*member)();
		float (*function)();
	} call;
	call.member = &tCloakSystem::fn_004382e3;
	return call.function();
}

// FUNCTION: STARFLEETOP 0x00514ad8
tAICloakOfficer::tAICloakOfficer(int aShipID, tAIHelmOfficer *aHelm, tObject_005237dc *aPower)
	: tAIOfficer(aShipID), field_0x14(false), field_0x28(aHelm), field_0x2c(aPower), field_0x30(0)
{
	field_0x18 = fn_004382e3_call();
	tEntityShip *ship = (tEntityShip *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID);
	if (ship)
	{
		tCloakSystem *cloak = ship->field_ad4->vfunction95();
		if (cloak)
		{
			field_0x20 = (float)cloak->vfunction101();
			tBaseWeapon **weapons = (tBaseWeapon **)ship->field_ad4->vfunction57();
			for (int i = 0; i < 25; i++)
			{
				tBaseWeapon *weapon = weapons[i];
				if (weapon)
				{
					int type = weapon->fWeaponType;
					if ((type < 8 || type > 0xe) && type < 0x30)
						field_0x34[field_0x30++] = weapon;
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00514ba4
bool tAICloakOfficer::vfunction3()
{
	tEntityShip *ship = (tEntityShip *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID);
	if (ship)
	{
		if (ship->field_ad4->vfunction95())
			return g_0090b734->mIsThisABlackHoleMap() ? false : true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00514bd7
void tAICloakOfficer::fn_00514bd7(char param_1)
{
	tEntityShip *ship = (tEntityShip *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID);
	if (ship)
	{
		tCloakSystem *cloak = ship->field_ad4->vfunction95();
		if (cloak)
		{
			if (param_1)
			{
				cloak->vfunction62();
			}
			else
			{
				cloak->vfunction63();
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00514c16
void tAICloakOfficer::vfunction2(int *param_1, int param_2)
{
	bool flag;
	tEntityShip *ship = (tEntityShip *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID);
	if (!ship || param_2 == -1)
		return;
	if (!((tEntityMgr *)&gObject_008e1060)->fn_0042496f(param_2))
		return;
	tCloakSystem *cloak = ship->field_ad4->vfunction95();
	if (!cloak)
		return;

	// MATCH-ONLY: the members at +0x14 to +0x2c, read by offset. The object is 0x70 bytes, but
	// declaring them lowers the partial score of tAICaptain's constructor (see the class).
	// HYPOTHESIS: the names of the locals; the function called on the ship is not known to be a speed.
	int speed = (int)ship->fn_00410168();
	if (!*(bool *)((char *)this + 0x14) && speed > 400)
		return;
	if (fField08 && speed <= 400)
	{
		int state = cloak->vfunction102(&flag);
		if (state >= 1 && state <= 6)
			*(bool *)((char *)this + 0x14) = true;
		else
			*(bool *)((char *)this + 0x14) = false;

		*(float *)((char *)this + 0x1c) = ship->field_ad4->vfunction1();
		float used = (*(tObject_005237dc **)((char *)this + 0x2c))->fn_00523967();
		if (!*(bool *)((char *)this + 0x14))
			used += *(float *)((char *)this + 0x20);
		bool wanted = fn_00514d8e();
		float spare = *(float *)((char *)this + 0x1c) - used - *(float *)((char *)this + 0x24);
		if (wanted && spare > 0.0f)
		{
			if (!*(bool *)((char *)this + 0x14))
			{
				*(bool *)((char *)this + 0x14) = true;
				cloak->vfunction62();
			}
			float limit = spare / ship->vfunction55();
			if (limit > 31.0f)
				limit = 31.0f;
			else if (limit < 1.0f)
				limit = 0.0f;
			(*(tAIHelmOfficer **)((char *)this + 0x28))->fn_0051696c(limit);
		}
		else if (*(bool *)((char *)this + 0x14) == true)
		{
			*(bool *)((char *)this + 0x14) = false;
			cloak->vfunction63();
			(*(tAIHelmOfficer **)((char *)this + 0x28))->fn_0051696c(31.0f);
		}
	}
	else if (*(bool *)((char *)this + 0x14))
	{
		*(bool *)((char *)this + 0x14) = false;
		cloak->vfunction63();
	}
}
