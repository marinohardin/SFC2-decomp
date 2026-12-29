// Unit:      unsorted/tAIOfficer_0051A0B1.cpp
// Functions: 0x0051a0b1 to 0x0051a0b1, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tEntityShip.h"

// HYPOTHESIS: a member of the officers' base (see the class). It adds up a value for each of the
// ship's 25 hardpoints against a target: the result counts only what passes the test at
// 0x00429103, and *param_6 receives the sum of all of it.
// FUNCTION: STARFLEETOP 0x0051a0b1
float tAIOfficer::fn_0051a0b1(int param_1, float aDistance, float param_3, tEntityShip *aShip, tEntityShip *aTarget, float *param_6)
{
	tObject_00429103 *object = (tObject_00429103 *)aShip->fn_004156e3();
	float total = 0.0f;
	if (param_6)
		*param_6 = 0.0f;
	int8u range = object->fn_00428cc3(param_1, aDistance);
	if (range == 0xff)
		return 0.0f;
	fn_00419a83_Object **entries = aShip->field_ad4->vfunction57();
	for (short i = 0; i < 25; i++)
	{
		if (entries[i])
		{
			tID id = aTarget->fID;
			float value = object->fn_00429130(i, id, param_1, range, param_3);
			if (value != 0.0f)
			{
				int count = object->fn_004290ee(i);
				for (int j = 0; j < count; j++)
				{
					if (object->fn_00429103(param_3, i, j))
						total += value;
					if (param_6)
						*param_6 += value;
				}
			}
		}
	}
	return total;
}
