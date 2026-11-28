#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDroneRack.h"

// FUNCTION: STARFLEETOP 0x004dbd0e
tDroneRackF_Creator::tDroneRackF_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004dbd20
char* tDroneRackF_Creator::vfunction3()
{
	return g_00841ddc[36];
}

// FUNCTION: STARFLEETOP 0x004dbd26
tBaseWeapon* tDroneRackF_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 42;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDroneRack* rack = new tDroneRack(param_1, &arg);
	rack->vfunction12(36);
	rack->vfunction61(20);
	rack->vfunction92(72);
	rack->vfunction94(3, -1);
	rack->field_4b4 = 2.0f;
	rack->field_4b8 = g_0079e0d0[5];
	rack->fn_004db152();
	return rack;
}
