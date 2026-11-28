#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhotonTube.h"

// FUNCTION: STARFLEETOP 0x004e7082
tStandard_Photon_Creator::tStandard_Photon_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e7094
char* tStandard_Photon_Creator::vfunction3()
{
	return g_00841ddc[0];
}

// FUNCTION: STARFLEETOP 0x004e709a
tBaseWeapon* tStandard_Photon_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 15;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 400;
	tPhotonTube* w = new tPhotonTube(param_1, &arg);
	w->vfunction12(0);
	w->vfunction61(30);
	w->vfunction92(98);
	w->vfunction94(8, -1);
	w->vfunction57((arg.field_08 + 1) << 7);
	w->vfunction55((arg.field_08 + 1) << 7);
	w->vfunction145(param_2);
	return w;
}
