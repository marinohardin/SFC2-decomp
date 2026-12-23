#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: the base follows from the constructor's call to 0x00513eac; the override is
// tAIDisruptorOfficer's slot 12, at 0x0051285f here.
class tAIHellboreOfficer : public tAIWeaponOfficer
{
public:
	tAIHellboreOfficer(int aPowerParam, int aOfficerParam);
	virtual void vfunction12(int *param_1, int param_2);
};

// FUNCTION: STARFLEETOP 0x00512782
tAIHellboreOfficer::tAIHellboreOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x15, 0x16)
{
	if (fNumEntries > 0)
	{
		float value1 = fEntries[0].fWeapon->vfunction143(-1, 0);
		float value2 = fEntries[0].fWeapon->vfunction142(-1, 0);
		field_0x128[0] = tObject_00513d44(0, value1, value2, 0xff, 0);
		value1 = fEntries[0].fWeapon->vfunction143(-1, 1);
		value2 = fEntries[0].fWeapon->vfunction142(-1, 1);
		field_0x128[1] = tObject_00513d44(1, value1, value2, 0, 1);
	}
}
