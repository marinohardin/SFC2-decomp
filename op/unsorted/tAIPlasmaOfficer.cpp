#include "unsorted/tAIPlasmaOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "Source/entity/entity_physical.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00513712
void tAIPlasmaOfficer::vfunction2_for_tAIOfficer(int *param_1, int param_2)
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_0042496f(fShipID);
	if (ship && !((tShipSystems *)ship->field_0xad4)->vfunction143() && target && target->vfunction59() <= -1)
	{
		float power = fn_00524109();
		vfunction3_for_tPriorityPowerRequest(param_1, param_2, power);
	}
}

// FUNCTION: STARFLEETOP 0x00513782
void tAIPlasmaOfficer::vfunction12(int *param_1, int param_2)
{
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
	{
		fEntries[i].field_0xc = (int8u)fEntries[i].field_0x8;
		obj->field_0x13[i] = fEntries[i].field_0x8;
	}
}

// FUNCTION: STARFLEETOP 0x005137c5
float tAIPlasmaOfficer::vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3)
{
	if (param_2 == -1)
		return param_3;

	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
	{
		char count = fEntries[i].fWeapon->vfunction106();
		int n = 0;
		float f1 = field_0x128[fEntries[i].field_0x8].field_0x4;
		float f2 = field_0x128[fEntries[i].field_0x8].field_0x8;
		while (n < count && param_3 > 0.0f)
		{
			float cost = (fEntries[i].fWeapon->vfunction135(n) == 0.0f) ? f2 : f1;
			if (cost > param_3)
				break;
			param_3 -= cost;
			n++;
		}
		obj->field_0x24[i] = (n > 0) ? (float)(n / count) : 0.0f;
	}
	return param_3;
}
