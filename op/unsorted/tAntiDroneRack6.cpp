#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tAntiDroneRack.h"

// FUNCTION: STARFLEETOP 0x004d9851
tAntiDroneRack6::tAntiDroneRack6()
{
}

// FUNCTION: STARFLEETOP 0x004d9863
char* tAntiDroneRack6::vfunction3()
{
	return g_00841ddc[51];
}

// FUNCTION: STARFLEETOP 0x004d9869
tBaseWeapon* tAntiDroneRack6::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 57;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tAntiDroneRack* w = new tAntiDroneRack(param_1, &arg);
	w->vfunction12(51);
	w->vfunction61(20);
	w->vfunction92(59);
	w->vfunction94(3, -1);
	w->vfunction145(param_2);
	return w;
}
