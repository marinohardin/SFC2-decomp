#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// FUNCTION: STARFLEETOP 0x004e4378
tPhG_Creator::tPhG_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e438a
char* tPhG_Creator::vfunction3()
{
	return g_00841ddc[47];
}

// FUNCTION: STARFLEETOP 0x004e4390
tBaseWeapon* tPhG_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 12;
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
