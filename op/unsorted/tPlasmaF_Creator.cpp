#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPlasmaLauncher.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004e9500
tPlasmaF_Creator::tPlasmaF_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e9512
char* tPlasmaF_Creator::vfunction3()
{
	return g_00841ddc[16];
}

// FUNCTION: STARFLEETOP 0x004e9518
tBaseWeapon* tPlasmaF_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 3;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 430;
	tPlasmaLauncher* w = new tPlasmaLauncher(param_1, &arg);
	w->vfunction12(16);
	w->vfunction61(39);
	w->vfunction92(65);
	w->vfunction94(5, -1);
	w->vfunction145(param_2);
	tEntityShip* owner = (tEntityShip*)g_008e1060.fn_004249c0((tEntity*)param_1);
	if (owner && owner->field_874 == 1)
		w->vfunction74(5000.0f, 2.75f);
	return w;
}
