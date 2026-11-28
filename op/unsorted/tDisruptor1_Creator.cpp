#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDisruptorTube.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004da7e5
tDisruptor1_Creator::tDisruptor1_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004da7f7
char* tDisruptor1_Creator::vfunction3()
{
	return g_00841ddc[3];
}

// FUNCTION: STARFLEETOP 0x004da7fd
tBaseWeapon* tDisruptor1_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 23;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDisruptorTube* w = new tDisruptorTube(param_1, &arg);
	w->vfunction12(3);
	w->vfunction61(45);
	w->vfunction92(96);
	w->vfunction94(5, -1);
	w->vfunction145(param_2);
	tEntityShip* owner = (tEntityShip*)g_008e1060.fn_004249c0((tEntity*)param_1);
	if (owner && owner->field_874 == 1)
		w->vfunction74(5000.0f, 0.75f);
	return w;
}
