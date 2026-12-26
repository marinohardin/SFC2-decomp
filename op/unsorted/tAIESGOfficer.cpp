//	tAIESGOfficer.cpp: tAIESGOfficer, the ship captain's ESG officer.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"

extern tEntityMgr g_008e1060;
extern double g_0090bef0;


// HYPOTHESIS: derives from tAIWeaponOfficer (0x005120b5 reads its entry count and its four
// objects at 0x188). The meaning of the members from 0x400 on is not known.
class tAIESGOfficer : public tAIWeaponOfficer
{
public:
	tAIESGOfficer(int aPowerParam, int aOfficerParam);
	virtual void vfunction13(int *param_1, int param_2);
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3);
	// HYPOTHESIS: a member; returns a float that its callers discard.
	float fn_00512172();
	// MATCH-ONLY: an inline store that takes the double by value; the original reads the clock
	// again for the store, which a plain assignment does not give. Its real form is not known.
	void set_0x404(double aTime) { field_0x404 = (float)aTime; }
	// HYPOTHESIS: the name is the analysis's slot, as on the other weapon officers.
	int vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3);

	float field_0x400;              // +0x400
	float field_0x404;              // +0x404, HYPOTHESIS: the time of the last update
	float field_0x408[4];           // +0x408
	float field_0x418;              // +0x418
	float field_0x41c;              // +0x41c
};

// FUNCTION: STARFLEETOP 0x00511bd0
tAIESGOfficer::tAIESGOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x1e)
{
	int i;
	for (i = 0; i < 4; i++)
		field_0x408[i] = 0.0f;
	for (i = 0; i < fNumEntries; i++)
	{
		if (fEntries[i].fWeapon)
			fEntries[i].fWeapon->vfunction153(1);
	}
}

// FUNCTION: STARFLEETOP 0x0051208a
// HYPOTHESIS: the meaning; the name is the analysis's slot number. Passes the amount at 0x400
// to the power object.
void tAIESGOfficer::vfunction13(int *param_1, int param_2)
{
	fn_00512172();
	field_0x8->fn_005238d7(1, field_0x400, 0, field_0xc, param_1);
}

// FUNCTION: STARFLEETOP 0x005120b5
float tAIESGOfficer::vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3)
{
	float ratio = 1.0f;
	fn_00512172();
	if (field_0x418 == 0.0f)
		return param_3;

	if (field_0x41c > 0.0f)
	{
		if (param_3 > field_0x41c)
		{
			field_0x408[param_1[1] * 4 + param_1[2]] = field_0x400;
		}
		else
		{
			ratio = param_3 / field_0x418;
			field_0x408[param_1[1] * 4 + param_1[2]] = ratio;
			ratio /= field_0x400;
		}
	}

	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
		obj->field_0x24[i] = ratio;
	return ratio;
}

// FUNCTION: STARFLEETOP 0x00512172
// HYPOTHESIS: the meaning. Once per time step, raises the amount at 0x400 to the ship's missing
// fraction (slot 132 over slot 134) and clears it when nothing is missing.
float tAIESGOfficer::fn_00512172()
{
	double now = g_0090bef0;
	if (field_0x404 != now)
	{
		set_0x404(g_0090bef0);
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
		field_0x418 = ((tShipSystems *)ship->field_0xad4)->vfunction134();
		float missing = 1.0 - ((tShipSystems *)ship->field_0xad4)->vfunction132() / field_0x418;
		if (missing == 0.0f)
		{
			if (field_0x400 != 0.0f)
				field_0x400 = 0.0f;
		}
		else if (field_0x400 < missing)
			field_0x400 = missing;
		field_0x41c = field_0x418 * field_0x400;
	}
	return field_0x400;
}

// FUNCTION: STARFLEETOP 0x00512228
int tAIESGOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	if (param_2)
		return tAIWeaponOfficer::vfunction6_for_tAIOfficer(param_1, param_2, param_3);
	return 0;
}
