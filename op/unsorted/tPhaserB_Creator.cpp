#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserB.h"

// FUNCTION: STARFLEETOP 0x004e5238
tPhaserB_Creator::tPhaserB_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e524a
char* tPhaserB_Creator::vfunction3()
{
	return g_00841ddc[26];
}

// FUNCTION: STARFLEETOP 0x004e5250
tBaseWeapon* tPhaserB_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 36;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 250;
	tPhaserB* w = new tPhaserB(param_1, &arg);
	w->vfunction12(26);
	w->vfunction61(30);
	w->vfunction92(100);
	w->vfunction94(15, -1);
	return w;
}
