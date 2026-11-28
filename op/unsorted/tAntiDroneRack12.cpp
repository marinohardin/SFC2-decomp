#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tAntiDroneRack.h"

// FUNCTION: STARFLEETOP 0x004d992d
tAntiDroneRack12::tAntiDroneRack12()
{
}

// FUNCTION: STARFLEETOP 0x004d993f
char* tAntiDroneRack12::vfunction3()
{
	return g_00841ddc[52];
}

// FUNCTION: STARFLEETOP 0x004d9945
tBaseWeapon* tAntiDroneRack12::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 58;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tAntiDroneRack* w = new tAntiDroneRack(param_1, &arg);
	w->vfunction12(52);
	w->vfunction61(20);
	w->vfunction92(59);
	w->vfunction94(4, -1);
	return w;
}
