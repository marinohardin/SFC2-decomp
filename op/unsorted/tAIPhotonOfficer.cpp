#include "unsorted/tAIPhotonOfficer.h"

// FUNCTION: STARFLEETOP 0x00512e96
tAIPhotonOfficer::tAIPhotonOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0xf, 0x11)
{
	for (int i = 0; i < fNumEntries; i++)
		field_0x404[i] = 0.0f;
	if (fNumEntries > 0)
	{
		float value1 = fEntries[0].fWeapon->vfunction143(-1, 0);
		float value2 = fEntries[0].fWeapon->vfunction142(-1, 0);
		field_0x128[0] = tObject_00513d44(0, value1, value2, 0xff, 0);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 3);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 3);
		field_0x128[1] = tObject_00513d44(3, value1, value2, 0xff, 0);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 1);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 1);
		field_0x128[2] = tObject_00513d44(1, value1, value2, 0, 1);
	}
}
