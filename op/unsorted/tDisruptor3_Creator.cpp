#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDisruptorTube.h"

// FUNCTION: STARFLEETOP 0x004da9dc
tDisruptor3_Creator::tDisruptor3_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004da9ee
char* tDisruptor3_Creator::vfunction3()
{
	return g_00841ddc[5];
}

// FUNCTION: STARFLEETOP 0x004da9f4
tBaseWeapon* tDisruptor3_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 25;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDisruptorTube* w = new tDisruptorTube(param_1, &arg);
	w->vfunction12(5);
	w->vfunction61(45);
	w->vfunction92(98);
	w->vfunction94(8, -1);
	w->vfunction145(param_2);
	return w;
}
