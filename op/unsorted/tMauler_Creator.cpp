#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tMaulerBeam.h"

// FUNCTION: STARFLEETOP 0x004e1dac
tMauler_Creator::tMauler_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e1dbe
char* tMauler_Creator::vfunction3()
{
	return g_00841ddc[24];
}

// FUNCTION: STARFLEETOP 0x004e1dc4
tBaseWeapon* tMauler_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 32;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 200;
	tMaulerBeam* w = new tMaulerBeam(param_1, &arg);
	w->vfunction12(24);
	w->vfunction61(20);
	w->vfunction92(100);
	w->vfunction94(15, -1);
	return w;
}
