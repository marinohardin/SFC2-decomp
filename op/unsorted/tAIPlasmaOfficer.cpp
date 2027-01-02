#include "unsorted/tAIPlasmaOfficer.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tCloakSystem.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: slot 7 (offset 0x18) of the officer's vtable as 0x005135af calls it: it tests a
// 16-bit result, as tAIWeaponOfficer's 0x00513fd8 returns. tAIOfficer declares the slot void,
// which tAITractorOfficer's 0x0051b713 supports, so the shared header is left as it is.
struct c_005135af_Officer
{
	virtual void vfunction1(); virtual void vfunction2(); virtual void vfunction3();
	virtual void vfunction4(); virtual void vfunction5(); virtual void vfunction6();
	virtual short vfunction7();
};

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: shared shutdown callback registered at startup; its original name is unknown.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005132b2
void fn_005132b2()
{
	atexit(fn_004bd431);
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global matrix at 0x0096d930; its original name is unknown.
// FUNCTION: STARFLEETOP 0x005132c3
tMatrix g_0096d930;

// FUNCTION: STARFLEETOP 0x005135af
int tAIPlasmaOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(field_0x30);
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (target && (!((tEntityShip *)target)->fn_00419c87() ||
		((tEntityShip *)ship)->field_874 == 1 ||
		((tEntityShip *)ship)->fn_00419c87()))
	{
		int res = tAIWeaponOfficer::vfunction6_for_tAIOfficer(param_1, param_2, param_3);
		double limit = (((c_005135af_Officer *)this)->vfunction7() == 0) ? 0.1 : 0.02;
		if (res == 0)
		{
			fn_0090be9c_type *p90be9c = g_0090be9c;
			if ((double)p90be9c->vfunction7() / (double)p90be9c->field_20 < limit)
			{
				tCloakSystem *cloak = (tCloakSystem *)((tShipSystems *)target->field_0xad4)->vfunction96();
				bool flag;
				if (cloak && !cloak->vfunction102(&flag))
					return 0;
				if (fField10 && !fField10->fn_00525270(fShipID))
					return 0;
				int dummy;
				if (fField10 && !fField10->fn_005259b2(fShipID, field_0x30, 0, &dummy, 0))
					return 0;
				if (gObject_0096eca8.fn_0052944d(0.0f, param_1) > 60.0)
					return 0;
				for (int i = 0; i < fNumEntries; i++)
				{
					if (!fEntries[i].fWeapon->vfunction137())
						return 0;
				}
			}
		}
		return res;
	}
	return 0;
}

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
	float val;
	if (gObject_0096eca8.fn_00528fd1(400.0f, fShipID, field_0x30, param_3->field_0x10, &val))
	{
		result = param_2->fn_00429220(
			fEntries[param_1].fIndex, param_3->field_0x0, val);
		if (result / ((float *)((char *)this + 0x400))[param_1] < 0.2f)
			result = 0.0f;
	}
	return result;
}
