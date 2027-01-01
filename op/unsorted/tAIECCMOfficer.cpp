// Unit:      unsorted/tAIECCMOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tPriorityPowerRequest.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0042496f_member96.h"

extern tEntityMgr g_008e1060;

int fn_0043ecde(float param_1);
int fn_0043ed12(int param_1);

// MATCH-ONLY: the officer's own data, from its 0x1c, is read by offset and not declared in the
// class, for the reason given in the second vfunction2 below.
// HYPOTHESIS: the members' meanings: +0x1c float (the priority asked), +0x20 float (the power
// asked), +0x24 byte (the current setting), +0x25 byte (the number of settings), +0x28 three
// 12-byte settings (an int level, a float cost, a float priority), +0x4c bool, +0x4e a 16-bit count.
#define ECCM_MEMBER(type, offset) (*(type *)((char *)this + (offset)))
#define ECCM_SETTING(type, offset) (*(type *)((char *)this + ECCM_MEMBER(unsigned char, 0x25) * 12 + (offset)))

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e260; its name is not known.
// FUNCTION: STARFLEETOP 0x005152e9
// FUNCTION: STARFLEETOP 0x005152fa
g_0096d858_Owner g_0096e260;

// MATCH-ONLY: the members are written by offset, as the macros above explain, and 0x1c before
// 0x4c, which gives the original's FPU load order.
// FUNCTION: STARFLEETOP 0x0051530c
tAIECCMOfficer::tAIECCMOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
	ECCM_MEMBER(unsigned char, 0x24) = 0;
	ECCM_MEMBER(unsigned char, 0x25) = 0;
	ECCM_MEMBER(float, 0x1c) = 0.0f;
	ECCM_MEMBER(bool, 0x4c) = false;
	ECCM_MEMBER(float, 0x20) = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00515397
void tAIECCMOfficer::vfunction2(int *param_1, int param_2)
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(param_2);
	if (!fField08 || param_2 == -1 || ((tEntityShip *)ship)->fn_00419c87() || !ship || !target)
		return;
	tObject_0042496f_member96 *cloak = ship->field_0xad4->vfunction96();
	bool flag;
	if (cloak && cloak->vfunction102(&flag))
		return;
	ECCM_MEMBER(unsigned char, 0x24) = 0;
	if (fField0c < 0.3)
		return;
	tSensorGroupSystem *sensors = (tSensorGroupSystem *)ship->field_0xad4->vfunction85();
	if (!sensors)
		return;
	float limit;
	if (ECCM_MEMBER(bool, 0x4c))
		limit = 6.0f;
	else
		limit = 6 - ECCM_MEMBER(unsigned short, 0x4e);
	ECCM_MEMBER(float, 0x20) = 0.0f;
	ECCM_MEMBER(float, 0x1c) = 0.0f;
	float value = sensors->fn_0043e78a(0);
	value -= sensors->fn_0043e761();
	if (value < 0.0f)
	{
		float need = -value;
		int shift = fn_0043ecde(need);
		if (shift > 0)
		{
			ECCM_MEMBER(unsigned char, 0x25) = 0;
			float total = 0.0f;
			for (int i = 0, level = shift; i < 3 && level > 0; i++, level--)
			{
				int points = need - fn_0043ed12(level) + 1.0f - total;
				float cost = points;
				float sum = cost + total;
				if (sum > limit)
					break;
				total = sum;
				ECCM_SETTING(int, 0x28) = sum;
				ECCM_SETTING(float, 0x2c) = cost;
				if (points != 0)
					ECCM_SETTING(float, 0x30) = level * 100.0f / cost;
				else
				{
					ECCM_SETTING(float, 0x30) = 1000.0f;
					ECCM_MEMBER(unsigned char, 0x24)++;
				}
				ECCM_MEMBER(unsigned char, 0x25)++;
			}
			unsigned char current = ECCM_MEMBER(unsigned char, 0x24);
			if (ECCM_MEMBER(unsigned char, 0x25) > current)
			{
				ECCM_MEMBER(float, 0x20) = *(float *)((char *)this + current * 12 + 0x2c);
				ECCM_MEMBER(float, 0x1c) = *(float *)((char *)this + current * 12 + 0x30);
			}
			else
			{
				ECCM_MEMBER(float, 0x20) = 0.0f;
				ECCM_MEMBER(float, 0x1c) = 0.0f;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00515599
float tAIECCMOfficer::vfunction3_for_tExtraEnergyRequest()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	// HYPOTHESIS: 0x13 is a kind of ship that asks for no power here.
	if (ship->field_0x870 == 0x13)
		return 0.0f;
	// HYPOTHESIS: a float in the officer's own data, at its 0x20.
	// MATCH-ONLY: read by offset from the amount, for the reason given in vfunction2.
	return (&field_0x4)[2];
}

// FUNCTION: STARFLEETOP 0x005155bf
void tAIECCMOfficer::vfunction2()
{
	// HYPOTHESIS: 0x00524109 reads and clears only tEnergyRequest's amount, so this request calls
	// it too, though the symbol table puts it on tPriorityPowerRequest.
	// MATCH-ONLY: the request is found from its amount (4 bytes in, past the vftable pointer),
	// because a cast of this to tPriorityPowerRequest tests for null.
	float power = reinterpret_cast<tPriorityPowerRequest *>(&field_0x4 - 1)->fn_00524109();
	float level = 0.0f;
	// HYPOTHESIS: a double; a float total adds a copy on the FPU stack.
	double total = 0.0;
	// HYPOTHESIS: the officer's own data, from its 0x25 (the number of settings) and 0x28
	// (12-byte settings: a value, then the power it adds to the total needed).
	// MATCH-ONLY: read by offset from the amount (the officer's 0x18) and not declared in the
	// class: the officer is 0x50 bytes, but giving it that size in tAICaptain.h moves the code of
	// the partial tAICaptain constructor and lowers its score.
	for (int i = 0; i < reinterpret_cast<const unsigned char *>(&field_0x4)[0xd]; i++)
	{
		const float *cost = &field_0x4 + 5 + i * 3;
		total += *cost;
		if (power < total)
			break;
		level = reinterpret_cast<const int *>(cost)[-1];
	}
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship)
	{
		tSensorGroupSystem *sensors = (tSensorGroupSystem *)ship->field_0xad4->vfunction85();
		if (sensors)
		{
			tMinMaxInt *eccm = &sensors->field_f8;
			eccm->vfunction2(level);
		}
	}
}
