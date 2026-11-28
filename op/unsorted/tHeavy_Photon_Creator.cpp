#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tHeavyPhotonTube.h"

// FUNCTION: STARFLEETOP 0x004e08ee
tHeavy_Photon_Creator::tHeavy_Photon_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e0900
char* tHeavy_Photon_Creator::vfunction3()
{
	return g_00841ddc[2];
}

// FUNCTION: STARFLEETOP 0x004e0906
tBaseWeapon* tHeavy_Photon_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 17;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 250;
	tHeavyPhotonTube* w = new tHeavyPhotonTube(param_1, &arg);
	w->vfunction12(2);
	w->vfunction61(30);
	w->vfunction92(100);
	w->vfunction94(14, -1);
	w->vfunction57((arg.field_08 + 1) << 7);
	w->vfunction55((arg.field_08 + 1) << 7);
	w->vfunction145(param_2);
	return w;
}
