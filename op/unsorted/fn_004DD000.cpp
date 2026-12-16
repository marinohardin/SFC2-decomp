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

// FUNCTION: STARFLEETOP 0x004ddcb9
// FUNCTION: STARFLEETOP 0x004ddcaf
tESG_Creator g_ESG_Creator;
