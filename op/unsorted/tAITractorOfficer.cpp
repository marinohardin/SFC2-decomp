// Unit:      unsorted/tAITractorOfficer.cpp
// Functions: 0x0051b6a2 to 0x0051bc19, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tPriorityPowerRequest.h"
#include <stdlib.h>
#include "unsorted/fn_00524f48_List.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tEntityControlShip.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tObject_0090be60.h"

extern tEntityMgr g_008e1060;
extern float g_00795bf0;
// HYPOTHESIS: a range in the units of 0x00528fbc's distance.
extern float g_0096e6e8;

float __fastcall fn_00528a88(const float* value);

// FUNCTION: STARFLEETOP 0x0051b5ba
bool tAITractorOfficer::fn_005240fa(float amount)
{
	tEnergyRequest::fn_005240fa(amount);
	return false;
}

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e6f0; its name is not known.
// FUNCTION: STARFLEETOP 0x0051b667
// FUNCTION: STARFLEETOP 0x0051b678
g_0096d858_Owner g_0096e6f0;

extern float g_0079e29c;
extern float g_007962f8;

// FUNCTION: STARFLEETOP 0x0051b68f
float g_0096e6e8 = g_0079e29c * g_007962f8;

// FUNCTION: STARFLEETOP 0x0051b6a2
tAITractorOfficer::tAITractorOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
	// MATCH-ONLY: members of this class not declared yet (see vfunction6). HYPOTHESIS: their types.
	char *self = reinterpret_cast<char *>(this);
	*reinterpret_cast<float *>(self + 0x1c) = 0.0f;
	*reinterpret_cast<float *>(self + 0x20) = 0.0f;
	*reinterpret_cast<float *>(self + 0x24) = 0.0f;
	self[0x28] = 0;
	*reinterpret_cast<float *>(self + 0x2c) = 0.0f;
	self[0x30] = 0;
	*reinterpret_cast<int *>(self + 0x34) = 0;
}

// FUNCTION: STARFLEETOP 0x0051b70e
void tAITractorOfficer::vfunction6()
{
	// MATCH-ONLY: a flag of this class at +0x30, not declared yet: giving the class its members
	// changes the size tAICaptain's constructor allocates, and so that function's recorded score.
	// HYPOTHESIS: the flag is a byte; only this store of it is known.
	reinterpret_cast<char *>(this)[0x30] = 1;
}

// FUNCTION: STARFLEETOP 0x0051b713
void tAITractorOfficer::vfunction7()
{
	// MATCH-ONLY: the flag that vfunction6 sets, not declared yet (see there).
	reinterpret_cast<char *>(this)[0x30] = 0;
}

// HYPOTHESIS: decides whether to hold the target with the tractor beam: the power to ask for
// (+0x1c), and the priority of taking the target (+0x20) or of letting it go (+0x24), from the
// damage each ship is expected to do to the other. The locals' names are guesses.
// MATCH-ONLY: the members at +0x1c to +0x34, read by offset (see vfunction6).
// FUNCTION: STARFLEETOP 0x0051b718
void tAITractorOfficer::vfunction2(int *param_1, int param_2)
{
	if (!fField08 || param_2 == -1 || !g_008e1060.fn_0042496f(param_2))
		return;
	*(float *)((char *)this + 0x1c) = 0.0f;
	*(float *)((char *)this + 0x20) = 0.0f;
	*(float *)((char *)this + 0x24) = 0.0f;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
	if (!ship)
		return;
	bool flag;
	tCloakSystem *cloak = ship->field_ad4->vfunction95();
	if (cloak && cloak->vfunction102(&flag))
		return;
	tTractorSystem *tractor = ship->field_ad4->vfunction75();
	tHelmOfficerSystem *helm = ship->field_ad4->vfunction79();
	if (!tractor)
		return;
	// HYPOTHESIS: the original tests only the low byte of 0x0043bfc1's result.
	if (helm && (char)helm->fn_0043bfc1())
		return;
	float distance = gObject_0096eca8.fn_00528fbc(fShipID, param_2);
	*((char *)this + 0x29) = 0;
	int held = tractor->field_144;
	if (held != -1)
	{
		*((char *)this + 0x29) = 1;
		int relation = gObject_0090be60->fn_004275ae(fShipID, held);
		if (relation == 2 || relation == 3 || relation == 4 || relation == 7)
			return;
	}
	float power;
	if (!*((char *)this + 0x29))
	{
		if (!*((char *)this + 0x30) && g_0090be9c->fn_004105b4() > fField0c)
			return;
		if (!*((char *)this + 0x30) && fField0c < 0.3)
			return;
		if (!g_008e1060.fn_0042496f(param_2))
			return;
		// HYPOTHESIS: the original tests the result and gives both cases the same value.
		if (ship->field_ad4->vfunction75())
			power = 1.0f;
		else
			power = 1.0f;
	}
	else
	{
		power = tractor->field_148;
		if (power > 5.0f)
			power = 5.0f;
	}
	if (distance >= 100.0f)
		return;
	tEntityControlShip *control = (tEntityControlShip *)((tEntity *)ship)->vfunction8();
	tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(param_2);
	if (!control || !target)
		return;
	if (!*((char *)this + 0x30) && !*((char *)this + 0x29))
	{
		if (!*((char *)this + 0x28))
		{
			fn_00524f48_List *list = *(fn_00524f48_List **)((char *)this + 0x34);
			if (list && list->fn_00524f92(param_2))
				return;
			short shipAngle = gObject_0096eca8.fn_00529416(0.0f, fShipID, param_1);
			if (shipAngle > 0x1000)
				shipAngle = abs(shipAngle - 0x2000);
			short targetAngle = gObject_0096eca8.fn_00529416(0.0f, param_2, param_1);
			if (targetAngle > 0x1000)
				targetAngle = abs(targetAngle - 0x2000);
			*(float *)((char *)this + 0x20) = 0.0f;
			if (shipAngle > 0x800 && targetAngle < 0x800)
			{
				double now = g_0090bef0;
				if (*(float *)((char *)this + 0x2c) != 0.0f)
				{
					if (now - *(float *)((char *)this + 0x2c) < 0.5)
						return;
					if (distance >= g_0096e6e8 && gObject_0096eca8.fn_0052954f(0.0f, g_0096e6e8, param_1) >= 0.3f)
						return;
					float rate = control->fn_0042222a(ship->field_8a4, 0);
					if (rate != 0.0f)
					{
						float time = shipAngle / rate;
						if (fn_00528a88((const float *)&gObject_0096eca8) > time)
						{
							float given = fn_0051a0b1(0, distance, time, ship, target, 0);
							float limit = fn_0051a0b1(0, distance, time, target, ship, 0) * 0.8f;
							if (given > limit)
							{
								*(float *)((char *)this + 0x1c) = power;
								*(float *)((char *)this + 0x20) = (given - limit) / power;
							}
						}
					}
				}
				else
					*(float *)((char *)this + 0x2c) = now;
			}
			else
			{
				*(float *)((char *)this + 0x2c) = 0.0f;
				*(float *)((char *)this + 0x1c) = 0.0f;
				*(float *)((char *)this + 0x20) = 0.0f;
			}
		}
		else
		{
			float given = fn_0051a0b1(0, distance, g_00795bf0, ship, target, 0);
			float taken = fn_0051a0b1(0, distance, g_00795bf0, target, ship, 0);
			if (*((char *)this + 0x28))
			{
				float limit = taken * 0.8f;
				if (given >= limit)
				{
					*(float *)((char *)this + 0x1c) = power;
					*(float *)((char *)this + 0x20) = (given - limit) / power;
					return;
				}
			}
			if (*((char *)this + 0x29) && taken >= given)
			{
				*(float *)((char *)this + 0x1c) = power;
				*(float *)((char *)this + 0x24) = (taken - given) / power;
			}
		}
	}
	else
		*(float *)((char *)this + 0x1c) = power;
}

// FUNCTION: STARFLEETOP 0x0051bb69
void tAITractorOfficer::vfunction2()
{
	// MATCH-ONLY: the request is found from its amount (4 bytes in, past the vftable pointer),
	// because a cast of this to tPriorityPowerRequest tests for null.
	float amount = reinterpret_cast<tPriorityPowerRequest *>(&field_0x4 - 1)->fn_00524109();
	// MATCH-ONLY: members of this class not declared yet (see vfunction6). HYPOTHESIS: their types;
	// whether the beam is on (+0x28), a flag handed to the tractor system (+0x29) and a float (+0x2c).
	char &active = reinterpret_cast<char *>(this)[0x28];
	if (amount > 0.0f || active)
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
		if (ship)
		{
			tTractorSystem *tractor = ship->field_ad4->vfunction75();
			if (tractor)
			{
				if (active == 1)
				{
					if (!(amount > 0.0f))
					{
						tractor->vfunction63();
						active = 0;
					}
				}
				else
				{
					if (!reinterpret_cast<char *>(this)[0x29])
						tractor->fn_00454803(0);
					else
						tractor->fn_00454803(1);
					tValue<long> *power = &tractor->field_c4;
					power->vfunction2((long)amount);
					tractor->vfunction62();
					active = 1;
					*reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x2c) = 0.0f;
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051bc19
float tAITractorOfficer::vfunction6_for_tExtraEnergyRequest()
{
	// MATCH-ONLY: a member of this class at +0x24, not declared yet (see vfunction6).
	// HYPOTHESIS: a float, as this slot returns it.
	return *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x24);
}
