#include "unsorted/tAIPhotonOfficer.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: named constants, not literals, as in tAIDisruptorOfficer.cpp: 0x00512fdd reads
// them only after the byte store before them. The names are their addresses.
const float g_007afa2c = 80.0f;
const float g_007afa30 = 130.0f;

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096d8e8; its name is not known.
// FUNCTION: STARFLEETOP 0x00512e73
// FUNCTION: STARFLEETOP 0x00512e84
g_0096d858_Owner g_0096d8e8;

// FUNCTION: STARFLEETOP 0x00512e96
tAIPhotonOfficer::tAIPhotonOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0xf, 0x11)
{
	for (int i = 0; i < fNumEntries; i++)
		field_0x404[i] = 0.0f;
	if (fNumEntries > 0)
	{
		float value1 = fEntries[0].fWeapon->vfunction143(-1, 0);
		float value2 = fEntries[0].fWeapon->vfunction142(-1, 0);
		field_0x128[0] = tObject_00513d44(0, value1, value2, 0xff, 0);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 3);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 3);
		field_0x128[1] = tObject_00513d44(3, value1, value2, 0xff, 0);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 1);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 1);
		field_0x128[2] = tObject_00513d44(1, value1, value2, 0, 1);
	}
}

// FUNCTION: STARFLEETOP 0x00512fdd
void tAIPhotonOfficer::vfunction12(int *param_1, int param_2)
{
	if (param_2 == -1)
		return;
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
			{
				fEntries[i].field_0xc = 0;
				bool test = fn_005131d6(param_2);
				if (range > g_007afa30)
					fEntries[i].fWeapon->vfunction65(3);
				else if (!test && (fEntries[i].fWeapon->vfunction135(0) <= 1.8f ||
					(range >= g_007afa2c && gObject_0096eca8.fn_0052954f(0.0f, g_007afa2c,param_1) == 1000.0f)))
					obj->field_0x13[i] = 0;
				else
					obj->field_0x13[i] = 2;
				break;
			}
			case 1:
				fEntries[i].field_0xc = 2;
				if (range > g_007afa2c && gObject_0096eca8.fn_0052954f(0.0f, g_007afa2c,param_1) == 1000.0f)
					obj->field_0x13[i] = 0;
				else
					obj->field_0x13[i] = 2;
				break;
			case 3:
				fEntries[i].field_0xc = 1;
				if (range < g_007afa30 && gObject_0096eca8.fn_0052954f(0.0f, g_007afa30,param_1) == 1000.0f)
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
				fEntries[i].field_0xc = 2;
				obj->field_0x13[i] = 2;
			}
			else
			{
				fEntries[i].field_0xc = 2;
				obj->field_0x13[i] = 1;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x005131d6
bool tAIPhotonOfficer::fn_005131d6(int param_1)
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(param_1);
	if (ship && target)
	{
		char *first = (char *)ship->field_0xad4->vfunction76();
		char *second = (char *)target->field_0xad4->vfunction76();
		// HYPOTHESIS: the ID at 0x144 of what slot 76 returns; its class is not declared.
		if (first && second && (*(int *)(first + 0x144) == param_1 || *(int *)(second + 0x144) == fShipID))
			return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00513249
float tAIPhotonOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3)
{
	int8u kind = param_2->fn_00428ce4(fEntries[param_1].fIndex, param_3->field_0x0, param_3->field_0x4);
	float value = fEntries[param_1].fWeapon->vfunction120(kind);
	return tAIWeaponOfficer::vfunction18(param_1, param_2, param_3) - value;
}
