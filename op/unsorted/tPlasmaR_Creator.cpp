#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPlasmaLauncher.h"

// FUNCTION: STARFLEETOP 0x004e926d
tPlasmaR_Creator::tPlasmaR_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e927f
char* tPlasmaR_Creator::vfunction3()
{
	return g_00841ddc[13];
}

// FUNCTION: STARFLEETOP 0x004e9285
tBaseWeapon* tPlasmaR_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 0;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 600;
	tPlasmaLauncher* w = new tPlasmaLauncher(param_1, &arg);
	w->vfunction12(13);
	w->vfunction61(25);
	w->vfunction92(200);
	w->vfunction94(20, -1);
	w->vfunction145(param_2);
	return w;
}
