#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tFusionCannon.h"

// FUNCTION: STARFLEETOP 0x004df406
tStandard_Fusion_Creator::tStandard_Fusion_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004df418
char* tStandard_Fusion_Creator::vfunction3()
{
	return g_00841ddc[9];
}

// FUNCTION: STARFLEETOP 0x004df41e
tBaseWeapon* tStandard_Fusion_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 19;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 200;
	tFusionCannon* w = new tFusionCannon(param_1, &arg);
	w->vfunction12(9);
	w->vfunction61(31);
	w->vfunction92(61);
	w->vfunction94(6, -1);
	w->vfunction57((arg.field_08 + 1) << 7);
	w->vfunction55((arg.field_08 + 1) << 7);
	w->vfunction145(param_2);
	return w;
}
