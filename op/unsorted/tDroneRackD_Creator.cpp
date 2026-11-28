#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDroneRack.h"

// FUNCTION: STARFLEETOP 0x004dbb36
tDroneRackD_Creator::tDroneRackD_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004dbb48
char* tDroneRackD_Creator::vfunction3()
{
	return g_00841ddc[34];
}

// FUNCTION: STARFLEETOP 0x004dbb4e
tBaseWeapon* tDroneRackD_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 40;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDroneRack* rack = new tDroneRack(param_1, &arg);
	rack->vfunction12(34);
	rack->vfunction61(20);
	rack->vfunction92(72);
	rack->vfunction94(3, -1);
	rack->field_4b4 = 1.0f;
	rack->field_4b8 = g_0079e0d0[3];
	rack->fn_004db152();
	return rack;
}
