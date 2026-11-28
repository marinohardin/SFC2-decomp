#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tESG2.h"

// FUNCTION: STARFLEETOP 0x004ddccf
tESG_Creator::tESG_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004ddce1
char* tESG_Creator::vfunction3()
{
	return g_00841ddc[21];
}

// FUNCTION: STARFLEETOP 0x004ddce7
tBaseWeapon* tESG_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 30;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 200;
	tESG2* w = new tESG2(param_1, &arg);
	w->vfunction12(21);
	w->vfunction61(30);
	w->vfunction92(96);
	w->vfunction94(15, -1);
	w->vfunction57((arg.field_08 + 1) << 7);
	w->vfunction55((arg.field_08 + 1) << 7);
	w->vfunction145(param_2);
	return w;
}
