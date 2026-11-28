#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPlasmaLauncher.h"

// FUNCTION: STARFLEETOP 0x004e9348
tPlasmaS_Creator::tPlasmaS_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e935a
char* tPlasmaS_Creator::vfunction3()
{
	return g_00841ddc[14];
}

// FUNCTION: STARFLEETOP 0x004e9360
tBaseWeapon* tPlasmaS_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 1;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 500;
	tPlasmaLauncher* w = new tPlasmaLauncher(param_1, &arg);
	w->vfunction12(14);
	w->vfunction61(30);
	w->vfunction92(125);
	w->vfunction94(15, -1);
	w->vfunction145(param_2);
	return w;
}
