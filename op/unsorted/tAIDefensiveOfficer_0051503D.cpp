// Unit:      unsorted/tAIDefensiveOfficer_0051503D.cpp
// Functions: 0x0051503d to 0x005152ae, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/fn_005249c5_List.h"
#include "unsorted/tAIDefensiveOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00514fc8_owner.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_00528a11.h"
#include "unsorted/tObject_0096eca8.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0051503d
void tAIDefensiveOfficer::fn_0051503d(tObject_00528a11 aSelector)
{
	if (field_0x30 == g_00c7c120.fn_inline_28())
		return;
	field_0x30 = g_00c7c120.fn_inline_28();
	if (fField0c < 0.3)
		return;
	if (g_0090be9c->fn_004105b4() > fField0c)
		return;
	int i;
	float *table = field_0x3c[0];
	for (i = 0; i < 4; i++)
		table[i] = 0.0f;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
	if (!ship)
		return;
	if (field_0x28 == -1 || !g_008e1060.fn_0042496f(field_0x28))
		return;
	if (gObject_0096eca8.fn_0052944d(0.0f, (int *)&aSelector) > 300.0)
		return;
	field_0x4c[0] = ship->fn_004156b8(0);
	field_0x4c[5] = ship->fn_004156b8(1);
	field_0x4c[4] = ship->fn_004156b8(2);
	field_0x4c[3] = ship->fn_004156b8(3);
	field_0x4c[2] = ship->fn_004156b8(4);
	field_0x4c[1] = ship->fn_004156b8(5);
	field_0x38 = field_0x4c[0] == 0 && field_0x4c[1] == 0 && field_0x4c[2] == 0 &&
		field_0x4c[3] == 0 && field_0x4c[4] == 0 && field_0x4c[5] == 0;
	if (field_0x38)
		return;

	int facing = fn_00515288();
	float best = ((fn_00514fc8_owner *)this)->fn_00514fc8(facing);
	if (best > 0.01)
		field_0x3c[0][2] = best;
	else
		field_0x3c[0][2] = -1.0f;

	float divisor = 1.0f;
	int side = facing;
	for (i = 0; i < 3; i++)
	{
		if (--side < 0)
			side = 5;
		float value = ((fn_00514fc8_owner *)this)->fn_00514fc8(side) / divisor;
		if (value <= 0.01)
			divisor += 1.0;
		if (value > best)
			best = value;
		if (value > field_0x3c[0][1])
			field_0x3c[0][1] = value;
		divisor += 0.25;
	}

	divisor = 1.0f;
	side = facing;
	for (i = 0; i < 3; i++)
	{
		if (++side > 5)
			side = 0;
		float value = ((fn_00514fc8_owner *)this)->fn_00514fc8(side) / divisor;
		if (value <= 0.01)
			divisor += 1.0;
		if (value > best)
			best = value;
		if (value > field_0x3c[0][3])
			field_0x3c[0][3] = value;
		divisor += 0.25;
	}

	if (best > 0.0f)
	{
		for (i = 0; i < 4; i++)
		{
			if (table[i] > 0.0f)
				table[i] /= best;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00515288
int tAIDefensiveOfficer::fn_00515288()
{
	if (!g_008e1060.fn_0042496f(field_0x28))
		return 0;
	return field_0x20->fn_005249c5(fShipID, field_0x28);
}

// FUNCTION: STARFLEETOP 0x005152ae
int tAIDefensiveOfficer::fn_005152ae()
{
	if (!g_008e1060.fn_0042496f(field_0x28))
		return 0;
	return field_0x20->fn_005249c5(field_0x28, fShipID);
}
