#include "unsorted/tAIDisruptorOfficer.h"
#include "unsorted/tObject_0096eca8.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x005112b4
void fn_005112b4()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a matrix at 0x0096d660 that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x005112c5
tMatrix g_0096d660;

// HYPOTHESIS: a named constant, not a literal: 0x005113c3 reads it only after the byte store
// before it, which a literal does not wait for. The name is its address.
const float g_007af60c = 80.0f;

// FUNCTION: STARFLEETOP 0x005112d7
tAIDisruptorOfficer::tAIDisruptorOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x17, 0x1c)
{
	if (fNumEntries > 0)
	{
		float value1 = fEntries[0].fWeapon->vfunction143(-1, 0);
		float value2 = fEntries[0].fWeapon->vfunction142(-1, 0);
		field_0x128[0] = tObject_00513d44(0, value1, value2, 0xff, 0);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 1);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 1);
		field_0x128[1] = tObject_00513d44(1, value1, value2, 0, 1);
	}
}

// FUNCTION: STARFLEETOP 0x005113c3
void tAIDisruptorOfficer::vfunction12(int *param_1, int param_2)
{
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	if ((fField10 && !fField10->fn_00525270(fShipID)) || !fField10 ||
		fField10->fn_00525270(fShipID) == 4)
	{
		float range = gObject_0096eca8.fn_0052944d(0.0f, param_1);
		for (int i = 0; i < fNumEntries; i++)
		{
			switch (fEntries[i].fWeapon->vfunction66())
			{
			case 0:
				fEntries[i].field_0xc = 0;
				if (range >= 1.0f && (fEntries[i].fWeapon->vfunction135(0) <= 0.8f ||
					(range >= g_007af60c && gObject_0096eca8.fn_0052954f(0.0f, g_007af60c, param_1) == 1000.0f)))
					obj->field_0x13[i] = 0;
				else
					obj->field_0x13[i] = 1;
				break;
			case 1:
				fEntries[i].field_0xc = 1;
				if (range > g_007af60c && gObject_0096eca8.fn_0052954f(0.0f, g_007af60c, param_1) == 1000.0f)
					obj->field_0x13[i] = 0;
				else
					obj->field_0x13[i] = 1;
				break;
			}
		}
	}
	else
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
				fEntries[i].field_0xc = 0;
				obj->field_0x13[i] = 0;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00511531
float tAIDisruptorOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3)
{
	int8u value = param_2->fn_00428ce4(fEntries[param_1].fIndex, param_3->field_0x0, param_3->field_0x4);
	fEntries[param_1].fWeapon->vfunction120(value);
	return tAIWeaponOfficer::vfunction18(param_1, param_2, param_3);
}
