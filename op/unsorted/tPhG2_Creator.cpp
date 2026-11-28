#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// FUNCTION: STARFLEETOP 0x004e4447
tPhG2_Creator::tPhG2_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e4459
char* tPhG2_Creator::vfunction3()
{
	return g_00841ddc[48];
}

// FUNCTION: STARFLEETOP 0x004e445f
tBaseWeapon* tPhG2_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 13;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 50;
	tPhaserBank* w = new tPhaserBank(param_1, &arg);
	w->vfunction12(47);
	w->vfunction61(60);
	w->vfunction92(70);
	w->vfunction94(6, -1);
	return w;
}
