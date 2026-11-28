#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// FUNCTION: STARFLEETOP 0x004e403f
tXtraHeavyPhaser_Creator::tXtraHeavyPhaser_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e4051
char* tXtraHeavyPhaser_Creator::vfunction3()
{
	return g_00841ddc[49];
}

// FUNCTION: STARFLEETOP 0x004e4057
tBaseWeapon* tXtraHeavyPhaser_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 11;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 50;
	tPhaserBank* w = new tPhaserBank(param_1, &arg);
	w->vfunction12(49);
	w->vfunction61(50);
	w->vfunction92(250);
	w->vfunction94(10, -1);
	return w;
}
