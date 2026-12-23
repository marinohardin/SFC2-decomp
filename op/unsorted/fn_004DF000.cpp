#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tFusionCannon.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern const float g_0085653c;
// The exe's 89.9f constant (0x42b3cccc), one ulp below what a literal gives.
extern const float g_007a7530;

// FUNCTION: STARFLEETOP 0x004df200
int tFusionCannon::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	// HYPOTHESIS: an early return beside a result variable; the form closest to the exe's layout.
	int result = 0;
	if (field_fc == 1)
	{
		if (field_f4 > g_007a7530)
			return 1;
	}
	else if (field_f4 > 249.9f)
		result = 1;
	else if (fWeaponType == 20)
	{
		if (field_f4 >= g_0085653c)
			result = 1;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004df37b
bool tFusionCannon::vfunction134()
{
	if (field_3c < field_38 && fSecondCharge < field_38 && fThirdCharge < field_38 && fFourthCharge < field_38)
		return false;
	return vfunction106() > 0 && vfunction64();
}

// FUNCTION: STARFLEETOP 0x004df3f0
// FUNCTION: STARFLEETOP 0x004df3e6
tStandard_Fusion_Creator g_Standard_Fusion_Creator;
