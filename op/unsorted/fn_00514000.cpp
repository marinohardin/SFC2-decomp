// Unit:      unsorted/fn_00514000.cpp
// Functions: 0x00514d8e to 0x00514d8e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_004274f4.h"

// HYPOTHESIS: the members of tAICloakOfficer (0x70 bytes) that 0x00514d8e uses, by their use here
// and in 0x00514c16. They stand in a view because declaring them on the class lowers the partial
// score of tAICaptain's constructor (see the class).
class fn_00514d8e_view : public tAIOfficer
{
public:
	bool field_14;              // +0x14, the cloak is on
	float field_18;             // +0x18, a limit on what each bank's slot 135 returns
	float field_1c;             // +0x1c
	float field_20;             // +0x20
	float field_24;             // +0x24, the power the banks ask for
	tAIHelmOfficer *field_28;   // +0x28
	tObject_005237dc *field_2c; // +0x2c
	int8u field_30;             // +0x30, the number of weapons
	tBaseWeapon *field_34[15];  // +0x34
};

// FUNCTION: STARFLEETOP 0x00514d8e
bool tAICloakOfficer::fn_00514d8e()
{
	// MATCH-ONLY: the view above in place of the class's own members.
	fn_00514d8e_view *self = (fn_00514d8e_view *)this;
	float power = 0.0f;
	if (fField10)
		return ((tObject_004274f4 *)fField10)->fn_005252a2(fShipID);

	float limit;
	if (self->field_14)
		limit = self->field_18;
	else
	{
		if (g_0090be9c->fn_004105b4() > fField0c)
			return false;
		limit = self->field_18 * 2.0f;
	}

	int total = 0;
	for (int i = 0; i < self->field_30; i++)
	{
		int banks = self->field_34[i]->vfunction106();
		total += banks;
		float request = self->field_34[i]->vfunction143(-1, self->field_34[i]->vfunction66());
		for (int j = 0; j < banks; j++)
		{
			if (self->field_34[i]->vfunction135(j) <= limit)
				return false;
			power += request;
		}
	}
	self->field_24 = power;
	return total ? true : false;
}
