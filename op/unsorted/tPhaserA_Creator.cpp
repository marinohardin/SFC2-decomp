#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserA.h"

// FUNCTION: STARFLEETOP 0x004e4b2c
tPhaserA_Creator::tPhaserA_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e4b3e
char* tPhaserA_Creator::vfunction3()
{
	return g_00841ddc[25];
}

// FUNCTION: STARFLEETOP 0x004e4b44
tBaseWeapon* tPhaserA_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 35;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 250;
	tPhaserA* w = new tPhaserA(param_1, &arg);
	w->vfunction12(25);
	w->vfunction61(30);
	w->vfunction92(100);
	w->vfunction94(15, -1);
	return w;
}
