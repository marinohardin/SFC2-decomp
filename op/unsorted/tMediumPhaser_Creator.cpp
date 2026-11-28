#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// FUNCTION: STARFLEETOP 0x004e3ea7
tMediumPhaser_Creator::tMediumPhaser_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e3eb9
char* tMediumPhaser_Creator::vfunction3()
{
	return g_00841ddc[45];
}

// FUNCTION: STARFLEETOP 0x004e3ebf
tBaseWeapon* tMediumPhaser_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 9;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 50;
	tPhaserBank* w = new tPhaserBank(param_1, &arg);
	w->vfunction12(45);
	w->vfunction61(50);
	w->vfunction92(30);
	w->vfunction94(4, -1);
	return w;
}
