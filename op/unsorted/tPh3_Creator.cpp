#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// FUNCTION: STARFLEETOP 0x004e42a9
tPh3_Creator::tPh3_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e42bb
char* tPh3_Creator::vfunction3()
{
	return g_00841ddc[46];
}

// FUNCTION: STARFLEETOP 0x004e42c1
tBaseWeapon* tPh3_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 10;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 25;
	tPhaserBank* w = new tPhaserBank(param_1, &arg);
	w->vfunction12(46);
	w->vfunction61(55);
	w->vfunction92(12);
	w->vfunction94(2, -1);
	return w;
}
