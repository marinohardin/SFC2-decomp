#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tESG2.h"
#include "unsorted/tShipSystems.h"

// FUNCTION: STARFLEETOP 0x004dd1e5
bool tESG2::vfunction134()
{
	bool result = false;
	int i = 0;
	if (field_4c0 == 0 && vfunction106() > 0
		&& ((tShipSystems *)field_2c)->vfunction132() >= 0.0f
		&& vfunction64())
	{
		char count = vfunction106();
		for (; i < count; i++)
		{
			if (field_480[i] < 1e-06)
			{
				result = true;
				break;
			}
		}
	}
	return result;
}

// HYPOTHESIS: a float constant (1.0) kept at its own address next to tESG2's vftable, not a pooled literal.
extern const float g_007a6da4;

// FUNCTION: STARFLEETOP 0x004dd30d
int tESG2::vfunction156()
{
	int total = 0;
	int count = vfunction106();
	for (int i = 0; i < count; i++)
	{
		if (field_490[i] > 0.0f && field_490[i] <= g_007a6da4)
			total += field_4a0[i];
	}
	return total;
}

// FUNCTION: STARFLEETOP 0x004ddcb9
// FUNCTION: STARFLEETOP 0x004ddcaf
tESG_Creator g_ESG_Creator;
