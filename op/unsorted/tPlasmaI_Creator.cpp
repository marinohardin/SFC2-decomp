#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPlasmaLauncher.h"

// FUNCTION: STARFLEETOP 0x004e961b
tPlasmaI_Creator::tPlasmaI_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e962d
char* tPlasmaI_Creator::vfunction3()
{
	return g_00841ddc[17];
}

// FUNCTION: STARFLEETOP 0x004e9633
tBaseWeapon* tPlasmaI_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 4;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 430;
	tPlasmaLauncher* w = new tPlasmaLauncher(param_1, &arg);
	w->vfunction12(17);
	w->vfunction61(25);
	w->vfunction92(32);
	w->vfunction94(5, -1);
	w->vfunction145(param_2);
	return w;
}
