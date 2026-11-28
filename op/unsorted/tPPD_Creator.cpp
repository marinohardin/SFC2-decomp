#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPPD.h"

// FUNCTION: STARFLEETOP 0x004eb213
tPPD_Creator::tPPD_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004eb225
char* tPPD_Creator::vfunction3()
{
	return g_00841ddc[23];
}

// FUNCTION: STARFLEETOP 0x004eb22b
tBaseWeapon* tPPD_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 29;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 200;
	tPPD* w = new tPPD(param_1, &arg);
	w->vfunction12(23);
	w->vfunction61(30);
	w->vfunction92(100);
	w->vfunction94(15, -1);
	w->vfunction145(param_2);
	return w;
}
