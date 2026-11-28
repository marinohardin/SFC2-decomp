#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tHeavyDisruptorTube.h"

// FUNCTION: STARFLEETOP 0x004dfe8f
tHeavyDisruptor_Creator::tHeavyDisruptor_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004dfea1
char* tHeavyDisruptor_Creator::vfunction3()
{
	return g_00841ddc[8];
}

// FUNCTION: STARFLEETOP 0x004dfea7
tBaseWeapon* tHeavyDisruptor_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 28;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 200;
	tHeavyDisruptorTube* w = new tHeavyDisruptorTube(param_1, &arg);
	w->vfunction12(8);
	w->vfunction61(45);
	w->vfunction92(99);
	w->vfunction94(12, -1);
	w->vfunction145(param_2);
	return w;
}
