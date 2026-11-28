#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// FUNCTION: STARFLEETOP 0x004e3f76
tLightPhaser_Creator::tLightPhaser_Creator()
{
}

char* tLightPhaser_Creator::vfunction3()
{
	return g_00841ddc[46];
}

// FUNCTION: STARFLEETOP 0x004e3f88
tBaseWeapon* tLightPhaser_Creator::vfunction2(int param_1, int param_2)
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
