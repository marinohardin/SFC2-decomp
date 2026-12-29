// Unit:      unsorted/tAICloakOfficer_00514D8E.cpp
// Functions: 0x00514d8e to 0x00514d8e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_004274f4.h"

// FUNCTION: STARFLEETOP 0x00514d8e
bool tAICloakOfficer::fn_00514d8e()
{
	float power = 0.0f;
	if (fField10)
		return ((tObject_004274f4 *)fField10)->fn_005252a2(fShipID);

	float limit;
	if (field_0x14)
		limit = field_0x18;
	else
	{
		if (g_0090be9c->fn_004105b4() > fField0c)
			return false;
		limit = field_0x18 * 2.0f;
	}

	int total = 0;
	for (int i = 0; i < field_0x30; i++)
	{
		int banks = field_0x34[i]->vfunction106();
		total += banks;
		float request = field_0x34[i]->vfunction143(-1, field_0x34[i]->vfunction66());
		for (int j = 0; j < banks; j++)
		{
			if (field_0x34[i]->vfunction135(j) <= limit)
				return false;
			power += request;
		}
	}
	field_0x24 = power;
	return total ? true : false;
}
