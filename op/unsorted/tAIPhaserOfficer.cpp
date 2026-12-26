//	tAIPhaserOfficer.cpp: tAIPhaserOfficer, the ship captain's phaser officer.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"

extern tEntityMgr g_008e1060;
extern double g_0090bef0;

// HYPOTHESIS: the base is inferred from the offsets 0x00512c58 and 0x00512c83 read only.
class tAIPhaserOfficer : public tAIWeaponOfficer
{
public:
	tAIPhaserOfficer(int aPowerParam, int aOfficerParam);
	// HYPOTHESIS: slot 2 of tAIOfficer: asks for the power again and hands the selected
	// object's share to the ship's systems.
	void fn_00512bfe(int *param_1, int param_2);
	virtual void vfunction13(int *param_1, int param_2);
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3);
	// HYPOTHESIS: a member; returns a float that its callers discard.
	float fn_00512d7e();
	// HYPOTHESIS: flags the entries whose weapon has the value 0xe at 0xf8; both arguments unused.
	void fn_00512e34(int *param_1, int param_2);
	// MATCH-ONLY: an inline store that takes the double by value; the original reads the clock
	// again for the store, which a plain assignment does not give. Its real form is not known.
	void set_0x404(double aTime) { field_0x404 = (float)aTime; }

	float field_0x400;              // +0x400
	float field_0x404;              // +0x404
	float field_0x408[4];           // +0x408
	float field_0x418;              // +0x418
	float field_0x41c;              // +0x41c
};

// FUNCTION: STARFLEETOP 0x00512bb1
tAIPhaserOfficer::tAIPhaserOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 8, 0xe),
	  field_0x400(0.0f), field_0x418(0.0f), field_0x41c(0.0f)
{
	for (int i = 0; i < 4; i++)
		field_0x408[i] = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00512bfe
void tAIPhaserOfficer::fn_00512bfe(int *param_1, int param_2)
{
	float power = fn_00524109();
	vfunction3_for_tPriorityPowerRequest(param_1, param_2, power);
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	((tShipSystems *)ship->field_0xad4)->vfunction114(field_0x408[param_1[1] * 4 + param_1[2]]);
}

// FUNCTION: STARFLEETOP 0x00512c58
// HYPOTHESIS: the meaning; the name is the analysis's slot number. Passes the amount at 0x41c
// to the power object.
void tAIPhaserOfficer::vfunction13(int *param_1, int param_2)
{
	fn_00512d7e();
	field_0x8->fn_005238d7(0, field_0x41c, 0, field_0xc, param_1);
}

// FUNCTION: STARFLEETOP 0x00512c83
// HYPOTHESIS: the meaning; the name is the analysis's. Spends up to the amount at 0x41c of
// param_3, records the share for the selected object and each weapon entry, and returns what
// is left.
float tAIPhaserOfficer::vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2,
	float param_3)
{
	float share = 1.0f;
	fn_00512d7e();
	if (field_0x418 == 0.0f)
		return param_3;

	float left;
	if (field_0x41c > 0.0f)
	{
		if (param_3 > field_0x41c)
		{
			field_0x408[param_1[1] * 4 + param_1[2]] = field_0x400;
			left = param_3 - field_0x41c;
		}
		else
		{
			share = param_3 / field_0x418;
			field_0x408[param_1[1] * 4 + param_1[2]] = share;
			share /= field_0x400;
			left = 0.0f;
		}
	}
	else
	{
		field_0x408[param_1[1] * 4 + param_1[2]] = 0.0f;
		left = param_3;
	}

	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
		obj->field_0x24[i] = share;
	return left;
}

// FUNCTION: STARFLEETOP 0x00512d7e
// HYPOTHESIS: the meaning. Once per time step, raises the value at 0x400 towards the share the
// two slots of the ship's systems give.
float tAIPhaserOfficer::fn_00512d7e()
{
	double now = g_0090bef0;
	if (field_0x404 != now)
	{
		set_0x404(g_0090bef0);
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
		field_0x418 = ((tShipSystems *)ship->field_0xad4)->vfunction120();
		float share = 1.0 - ((tShipSystems *)ship->field_0xad4)->vfunction118() / field_0x418;
		if (share == 0.0f)
		{
			if (field_0x400 != 0.0f)
				field_0x400 = 0.0f;
		}
		else if (share > field_0x400)
			field_0x400 = share;
		field_0x41c = field_0x418 * field_0x400;
	}
	return field_0x400;
}

// FUNCTION: STARFLEETOP 0x00512e34
void tAIPhaserOfficer::fn_00512e34(int *param_1, int param_2)
{
	for (int i = 0; i < fNumEntries; i++)
	{
		if (fEntries[i].fWeapon->field_0xf8 == 0xe)
			fEntries[i].field_0xc = 1;
	}
}
