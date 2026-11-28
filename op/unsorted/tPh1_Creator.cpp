#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// FUNCTION: STARFLEETOP 0x004e4111
tPh1_Creator::tPh1_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e4123
char* tPh1_Creator::vfunction3()
{
	return g_00841ddc[44];
}

// FUNCTION: STARFLEETOP 0x004e4129
tBaseWeapon* tPh1_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 8;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 50;
	tPhaserBank* w = new tPhaserBank(param_1, &arg);
	w->vfunction12(44);
	w->vfunction61(50);
	w->vfunction92(68);
	w->vfunction94(5, -1);
	return w;
}
