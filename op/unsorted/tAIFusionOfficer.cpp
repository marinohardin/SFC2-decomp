// Unit:      unsorted/tAIFusionOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIESGLanceOfficer.h"
#include "unsorted/tAIFusionOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0096eca8.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

extern tEntityMgr g_008e1060;

void fn_004bd431();

// HYPOTHESIS: a named constant, not a literal, as in tAIDisruptorOfficer.cpp: 0x00512404 reads
// it only after the byte store before it. The name is its address.
const float g_007af7e4 = 80.0f;

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0051225c
void fn_0051225c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a matrix at 0x0096d780 that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x0051226d
tMatrix g_0096d780;

// FUNCTION: STARFLEETOP 0x0051227f
tAIFusionOfficer::tAIFusionOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x13, 0x14)
{
	if (fNumEntries > 0)
	{
		float value1 = fEntries[0].fWeapon->vfunction143(-1, 0);
		float value2 = fEntries[0].fWeapon->vfunction142(-1, 0);
		field_0x128[0] = tObject_00513d44(0, value1, value2, 0xff, 0);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 1);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 1);
		field_0x128[1] = tObject_00513d44(1, value1, value2, 0, 1);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 7);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 7);
		field_0x128[2] = tObject_00513d44(7, value1, value2, 1, 1);
	}
}

// FUNCTION: STARFLEETOP 0x005123a2
int tAIESGLanceOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(field_0x30);
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (!target || (target->fn_00419c87() && ship->field_0x874 != 1 && !((tEntityShip *)ship)->fn_00419c87()))
		return 0;
	return tAIWeaponOfficer::vfunction6_for_tAIOfficer(param_1, param_2, param_3);
}

// FUNCTION: STARFLEETOP 0x00512404
void tAIFusionOfficer::vfunction12(int *param_1, int param_2)
{
	if (param_2 == -1)
		return;
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	if ((!fField10 || fField10->fn_00525270(fShipID)) && fField10 &&
		fField10->fn_00525270(fShipID) != 4)
	{
		int state = fField10->fn_00525270(fShipID);
		for (int i = 0; i < fNumEntries; i++)
		{
			if (state == 1)
			{
				fEntries[i].field_0xc = 0;
				obj->field_0x13[i] = 0;
			}
			else if (state == 2)
			{
				fEntries[i].field_0xc = 1;
				obj->field_0x13[i] = 1;
			}
			else
			{
				fEntries[i].field_0xc = 2;
				obj->field_0x13[i] = 2;
			}
		}
	}
	else
	{
		float range = gObject_0096eca8.fn_0052944d(0.0f, param_1);
		for (int i = 0; i < fNumEntries; i++)
		{
			switch (fEntries[i].fWeapon->vfunction66())
			{
			case 7:
				fEntries[i].field_0xc = 2;
				obj->field_0x13[i] = 2;
				break;
			case 1:
				fEntries[i].field_0xc = 1;
				if (range > g_007af7e4 && gObject_0096eca8.fn_0052954f(0.0f, g_007af7e4, param_1) == 1000.0f)
					obj->field_0x13[i] = 0;
				else
					obj->field_0x13[i] = 1;
				break;
			case 0:
				fEntries[i].field_0xc = 0;
				if (fEntries[i].fWeapon->vfunction135(0) > 0.8f &&
					(range < g_007af7e4 || gObject_0096eca8.fn_0052954f(0.0f, g_007af7e4, param_1) != 1000.0f))
				{
					tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
					tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(param_2);
					if (ship && target && ship->fn_00414f41() * 1.5 < target->fn_00414f41())
						obj->field_0x13[i] = 1;
					else
						obj->field_0x13[i] = 2;
				}
				else
					obj->field_0x13[i] = 0;
				break;
			}
		}
	}
}
