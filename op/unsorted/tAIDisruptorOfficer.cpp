#include "unsorted/tAIDisruptorOfficer.h"
#include "unsorted/tObject_0096eca8.h"

// HYPOTHESIS: a named constant, not a literal: 0x005113c3 reads it only after the byte store
// before it, which a literal does not wait for. The name is its address.
const float g_007af60c = 80.0f;

// FUNCTION: STARFLEETOP 0x005113c3
void tAIDisruptorOfficer::vfunction12(int *param_1, int param_2)
{
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	if ((fField10 && !fField10->fn_00525270(fShipID)) || !fField10 ||
		fField10->fn_00525270(fShipID) == 4)
	{
		float range = gObject_0096eca8.fn_0052944d(0.0f, param_1);
		for (int i = 0; i < fNumEntries; i++)
		{
			switch (fEntries[i].fWeapon->vfunction66())
			{
			case 0:
				fEntries[i].field_0xc = 0;
				if (range >= 1.0f && (fEntries[i].fWeapon->vfunction135(0) <= 0.8f ||
					(range >= g_007af60c && gObject_0096eca8.fn_0052954f(0.0f, g_007af60c, param_1) == 1000.0f)))
					obj->field_0x13[i] = 0;
				else
					obj->field_0x13[i] = 1;
				break;
			case 1:
				fEntries[i].field_0xc = 1;
				if (range > g_007af60c && gObject_0096eca8.fn_0052954f(0.0f, g_007af60c, param_1) == 1000.0f)
					obj->field_0x13[i] = 0;
				else
					obj->field_0x13[i] = 1;
				break;
			}
		}
	}
	else
	{
		int state = fField10->fn_00525270(fShipID);
		for (int i = 0; i < fNumEntries; i++)
		{
			if (state == 1)
			{
				fEntries[i].field_0xc = 0;
				obj->field_0x13[i] = 0;
			}
			else if (state == 2)
			{
				fEntries[i].field_0xc = 1;
				obj->field_0x13[i] = 1;
			}
			else
			{
				fEntries[i].field_0xc = 0;
				obj->field_0x13[i] = 0;
			}
		}
	}
}
