#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserXBank.h"

// FUNCTION: STARFLEETOP 0x004e64c2
tPhX_Creator::tPhX_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e64d4
char* tPhX_Creator::vfunction3()
{
	return g_00841ddc[50];
}

// FUNCTION: STARFLEETOP 0x004e64da
tBaseWeapon* tPhX_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 14;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 50;
	tPhaserXBank* w = new tPhaserXBank(param_1, &arg);
	w->vfunction12(50);
	w->vfunction61(50);
	w->vfunction92(68);
	w->vfunction94(5, -1);
	return w;
}
