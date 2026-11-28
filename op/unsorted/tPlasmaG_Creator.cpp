#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPlasmaLauncher.h"

// FUNCTION: STARFLEETOP 0x004e9424
tPlasmaG_Creator::tPlasmaG_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e9436
char* tPlasmaG_Creator::vfunction3()
{
	return g_00841ddc[15];
}

// FUNCTION: STARFLEETOP 0x004e943c
tBaseWeapon* tPlasmaG_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 2;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 450;
	tPlasmaLauncher* w = new tPlasmaLauncher(param_1, &arg);
	w->vfunction12(15);
	w->vfunction61(35);
	w->vfunction92(100);
	w->vfunction94(10, -1);
	w->vfunction145(param_2);
	return w;
}
