#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDisruptorTube.h"

// FUNCTION: STARFLEETOP 0x004dab94
tDisruptorF_Creator::tDisruptorF_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004daba6
char* tDisruptorF_Creator::vfunction3()
{
	return g_00841ddc[7];
}

// FUNCTION: STARFLEETOP 0x004dabac
tBaseWeapon* tDisruptorF_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 27;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDisruptorTube* w = new tDisruptorTube(param_1, &arg);
	w->vfunction12(6);
	w->vfunction61(45);
	w->vfunction92(99);
	w->vfunction94(10, -1);
	w->vfunction145(param_2);
	w->vfunction74(5000.0f, 0.75f);
	return w;
}
