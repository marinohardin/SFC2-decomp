// Unit:      unsorted/tAIShieldReinforcementOfficer.cpp
// Functions: 0x0051aa59 to 0x0051adea, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tPriorityPowerRequest.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/fn_0090be9c_type.h"

// HYPOTHESIS: a float constant of the exe's; its value is not known here.
extern float g_00795620;
// HYPOTHESIS: the float constant 0.5 at 0x007959c8.
extern float g_007959c8;

// HYPOTHESIS: the six 12-byte records at 0x0096e5c8 and the 0x48-byte object built from
// pointers to them; neither has a name in the exe. The object's destructor is 0x004afa40.
struct fn_00524933_Entry
{
	int field_0x0[3];
};

extern fn_00524933_Entry g_0096e5c8[6];

class fn_00524933
{
public:
	fn_00524933(fn_00524933_Entry **entries, int count);
	long fn_005249e6(int aShipID, int *param, float *range);
	long fn_00524a9c(float *range);
	char field_0x0[0x48];
};

// HYPOTHESIS: a float of the exe's at 0x007afee8, the starting range.
extern float g_007afee8;

// FUNCTION: STARFLEETOP 0x0051aa59
tAIShieldReinforcementOfficer::tAIShieldReinforcementOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
	// MATCH-ONLY: the members at +0x1c and +0x20, written by offset, for the reason given in
	// the destructor.
	*(int *)((char *)this + 0x1c) = 0;
	fn_00524933_Entry *entries[6];
	for (int i = 0; i < 6; i++)
	{
		entries[i] = &g_0096e5c8[i];
	}
	*(fn_00524933 **)((char *)this + 0x20) = new fn_00524933(entries, 6);
}

// FUNCTION: STARFLEETOP 0x0051ab06
bool tAIShieldReinforcementOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID);
	if (ship && ship->field_0xad4->vfunction94())
	{
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0051aaea
// FUNCTION: STARFLEETOP 0x0051ab2f
tAIShieldReinforcementOfficer::~tAIShieldReinforcementOfficer()
{
	// MATCH-ONLY: a pointer member at +0x20, read by offset. The object is 0x24 bytes, but
	// declaring the members in tAICaptain.h lowers tAICaptain's constructor's partial score
	// (10.02% to 9.95%); declare them there once that constructor is closer to the original.
	// HYPOTHESIS: the type, from its destructor at 0x004afa40.
	delete *(fn_004afa40_Array **)((char *)this + 0x20);
}

// FUNCTION: STARFLEETOP 0x0051ab80
void tAIShieldReinforcementOfficer::vfunction2(int *param_1, int param_2)
{
	if (!fField08 || param_2 == -1)
		return;
	if (!((tEntityMgr *)&gObject_008e1060)->fn_0042496f(param_2))
		return;
	if (!((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID))
		return;
	if (g_0090be9c->fn_004105b4() > fField0c)
		return;
	fn_0051abd6(param_1);
}

// FUNCTION: STARFLEETOP 0x0051abd6
void tAIShieldReinforcementOfficer::fn_0051abd6(int *param_1)
{
	tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID);
	// MATCH-ONLY: the members at +0x1c and +0x20, by offset, for the reason given in the
	// destructor.
	*(long *)((char *)this + 0x1c) = 0;
	float range = g_007afee8;
	*(long *)((char *)this + 0x1c) |= fn_0051ac5b((*(fn_00524933 **)((char *)this + 0x20))->fn_005249e6(fShipID, param_1, &range));
	for (float total = range; total < 0.5f && ship->field_0x870 != 0x13; total += range)
	{
		*(long *)((char *)this + 0x1c) |= fn_0051ac5b((*(fn_00524933 **)((char *)this + 0x20))->fn_00524a9c(&range));
	}
}

// FUNCTION: STARFLEETOP 0x0051ac5b
long tAIShieldReinforcementOfficer::fn_0051ac5b(long facing)
{
	switch (facing)
	{
	case 0:
		return 0x01;
	case 1:
		return 0x20;
	case 2:
		return 0x10;
	case 3:
		return 0x08;
	case 4:
		return 0x04;
	case 5:
		return 0x02;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0051ac91
float tAIShieldReinforcementOfficer::vfunction3_for_tExtraEnergyRequest()
{
	// MATCH-ONLY: the member at +0x1c, read by offset, for the reason given in the destructor.
	// HYPOTHESIS: the type; only its test against zero is seen.
	if (*(int *)((char *)this + 0x1c))
	{
		return 1.0f;
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x0051aca5
float tAIShieldReinforcementOfficer::vfunction4_for_tExtraEnergyRequest()
{
	tAICaptain *captain = (tAICaptain *)g_p0090bed4->fn_005235a7(fShipID);
	if (captain && captain->field_0x3a44)
	{
		return 0.0f;
	}
	return g_00795620;
}

// FUNCTION: STARFLEETOP 0x0051acce
bool tAIShieldReinforcementOfficer::fn_005240fa(float amount)
{
	tEnergyRequest::fn_005240fa(amount);
	return true;
}

// FUNCTION: STARFLEETOP 0x0051ace0
void tAIShieldReinforcementOfficer::vfunction2()
{
	tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID);
	// HYPOTHESIS: 0x00524109 reads and clears only tEnergyRequest's amount, so this request calls
	// it too, though the symbol table puts it on tPriorityPowerRequest.
	// MATCH-ONLY: the request is found from its amount (4 bytes in, past the vftable pointer),
	// because a cast of this to tPriorityPowerRequest tests for null.
	float power = reinterpret_cast<tPriorityPowerRequest *>(&field_0x4 - 1)->fn_00524109();
	if (ship)
	{
		// HYPOTHESIS: slot 94 returns the ship's shield group: its slots 99 and 100 take the
		// facing ids 55 to 60.
		tShieldGroup *shields = (tShieldGroup *)ship->field_0xad4->vfunction94();
		if (shields)
		{
			if (power > 0.0f)
			{
				// MATCH-ONLY: the member at +0x1c, read by offset, for the reason given in the
				// destructor. Its bits are those 0x0051ac5b returns.
				if (*(long *)((char *)&field_0x4 + 4) & 0x01)
					shields->vfunction99(0x37);
				else
					shields->vfunction100(0x37);
				if (*(long *)((char *)&field_0x4 + 4) & 0x02)
					shields->vfunction99(0x38);
				else
					shields->vfunction100(0x38);
				if (*(long *)((char *)&field_0x4 + 4) & 0x20)
					shields->vfunction99(0x3c);
				else
					shields->vfunction100(0x3c);
				if (*(long *)((char *)&field_0x4 + 4) & 0x04)
					shields->vfunction99(0x39);
				else
					shields->vfunction100(0x39);
				if (*(long *)((char *)&field_0x4 + 4) & 0x08)
					shields->vfunction99(0x3a);
				else
					shields->vfunction100(0x3a);
				if (*(long *)((char *)&field_0x4 + 4) & 0x10)
					shields->vfunction99(0x3b);
				else
					shields->vfunction100(0x3b);
			}
			ship->field_0xad4->vfunction107(power);
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051adea
float tAIShieldReinforcementOfficer::vfunction6_for_tExtraEnergyRequest()
{
	// MATCH-ONLY: the member at +0x1c, read by offset, for the reason given in the destructor.
	if (*(int *)((char *)this + 0x1c))
	{
		return g_007959c8;
	}
	return 0.0f;
}
