#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tObject_0096eca8.h"

// HYPOTHESIS: the base and the override follow tAIPlasmaOfficer's; only slot 12 is declared here.
class tAIPPDOfficer : public tAIWeaponOfficer
{
public:
	tAIPPDOfficer(int aPowerParam, int aOfficerParam);
	virtual void vfunction12(int *param_1, int param_2);
	// HYPOTHESIS: the override of slot 11: nothing outside the weapon's range band.
	float fn_00513c27(int *param_1, int param_2, tObject_005142b3 *param_3, int param_4);
};

// FUNCTION: STARFLEETOP 0x00513a0b
tAIPPDOfficer::tAIPPDOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x1d)
{
	if (fNumEntries != 0)
	{
		float value1 = fEntries[0].fWeapon->vfunction143(-1, 0);
		float value2 = fEntries[0].fWeapon->vfunction142(-1, 0);
		field_0x128[0] = tObject_00513d44(0, value1, value2, 2, 0);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 1);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 1);
		field_0x128[1] = tObject_00513d44(1, value1, value2, 0, 1);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 2);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 2);
		field_0x128[2] = tObject_00513d44(2, value1, value2, 0xff, 0);
	}
}

// FUNCTION: STARFLEETOP 0x00513b2c
void tAIPPDOfficer::vfunction12(int *param_1, int param_2)
{
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	if ((!fField10 || fField10->fn_00525270(fShipID)) && fField10 && fField10->fn_00525270(fShipID) != 4)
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
		float distance = gObject_0096eca8.fn_0052944d(0.0f, param_1);
		for (int i = 0; i < fNumEntries; i++)
		{
			if (distance > 41.0f && distance < 160.0f)
				obj->field_0x13[i] = 1;
			else if (distance > 310.0f && distance < 410.0f)
				obj->field_0x13[i] = 2;
			else
				obj->field_0x13[i] = 0;
		}
	}
}

// HYPOTHESIS: the two range bounds are constants of their own: the exe holds this function's
// 410.0f apart from the one 0x00513b2c reads.
extern const float g_007afb10;
extern const float g_007afb14;

// FUNCTION: STARFLEETOP 0x00513c27
float tAIPPDOfficer::fn_00513c27(int *param_1, int param_2, tObject_005142b3 *param_3,
	int param_4)
{
	float distance = gObject_0096eca8.fn_0052944d(0.0f, param_1);
	if (distance > g_007afb10 && distance < g_007afb14)
		return vfunction11_for_tAIOfficer(param_1, param_2, param_3, param_4);
	return 0.0f;
}
