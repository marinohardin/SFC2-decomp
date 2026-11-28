#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDisruptorTube.h"

// FUNCTION: STARFLEETOP 0x004da900
tDisruptor2_Creator::tDisruptor2_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004da912
char* tDisruptor2_Creator::vfunction3()
{
	return g_00841ddc[4];
}

// FUNCTION: STARFLEETOP 0x004da918
tBaseWeapon* tDisruptor2_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 24;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDisruptorTube* w = new tDisruptorTube(param_1, &arg);
	w->vfunction12(4);
	w->vfunction61(45);
	w->vfunction92(97);
	w->vfunction94(7, -1);
	w->vfunction145(param_2);
	return w;
}
