#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tAntiDroneRack.h"

// FUNCTION: STARFLEETOP 0x004d99fc
tAntiDroneRack30::tAntiDroneRack30()
{
}

// FUNCTION: STARFLEETOP 0x004d9a0e
char* tAntiDroneRack30::vfunction3()
{
	return g_00841ddc[53];
}

// FUNCTION: STARFLEETOP 0x004d9a14
tBaseWeapon* tAntiDroneRack30::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 57;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tAntiDroneRack* w = new tAntiDroneRack(param_1, &arg);
	w->vfunction12(53);
	w->vfunction61(20);
	w->vfunction92(59);
	w->vfunction94(10, -1);
	return w;
}
