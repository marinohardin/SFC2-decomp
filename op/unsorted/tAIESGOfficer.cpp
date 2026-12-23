//	tAIESGOfficer.cpp: tAIESGOfficer, the ship captain's ESG officer.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: derives from tAIWeaponOfficer (0x005120b5 reads its entry count and its four
// objects at 0x188). The meaning of the members from 0x400 on is not known.
class tAIESGOfficer : public tAIWeaponOfficer
{
public:
	virtual void vfunction13(int *param_1, int param_2);
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3);
	// HYPOTHESIS: a member; returns a float that its callers discard.
	float fn_00512172();

	float field_0x400;              // +0x400
	char field_0x404[0x4];          // +0x404
	float field_0x408[4];           // +0x408
	float field_0x418;              // +0x418
	float field_0x41c;              // +0x41c
};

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
