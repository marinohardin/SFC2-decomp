#include "unsorted/tAIPlasmaOfficer.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "Source/entity/entity_physical.h"

extern tEntityMgr g_008e1060;

struct c_005138bf_Helper
{
	float fn_00429220(int param_1, int param_2, float param_3);
};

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

// FUNCTION: STARFLEETOP 0x005138bf
float tAIPlasmaOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3)
{
	if (field_0x30 < 0)
		return 0.0f;

	float result = 0.0f;
	tObject_005142b3_entry *entry = param_3;
	if (gObject_0096eca8.fn_00528fd1(400.0f, fShipID, field_0x30, entry->field_0x10, (float *)&param_3))
	{
		result = ((c_005138bf_Helper *)param_2)->fn_00429220(
			fEntries[param_1].fIndex, entry->field_0x0, *(float *)&param_3);
		if (result / ((float *)((char *)this + 0x400))[param_1] < 0.5f)
			return 0.0f;
	}
	return result;
}
