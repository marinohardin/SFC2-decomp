#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPlasmaLauncher.h"

// FUNCTION: STARFLEETOP 0x004e96f7
tPlasmaX_Creator::tPlasmaX_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e9709
char* tPlasmaX_Creator::vfunction3()
{
	return g_00841ddc[19];
}

// FUNCTION: STARFLEETOP 0x004e970f
tBaseWeapon* tPlasmaX_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 6;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 300;
	tPlasmaLauncher* w = new tPlasmaLauncher(param_1, &arg);
	w->vfunction12(19);
	w->vfunction61(25);
	w->vfunction92(200);
	w->vfunction94(20, -1);
	w->vfunction145(param_2);
	return w;
}
