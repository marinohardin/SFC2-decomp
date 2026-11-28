#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDroneRack.h"

// FUNCTION: STARFLEETOP 0x004dbdfb
tDroneRackG_Creator::tDroneRackG_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004dbe0d
char* tDroneRackG_Creator::vfunction3()
{
	return g_00841ddc[37];
}

// FUNCTION: STARFLEETOP 0x004dbe13
tBaseWeapon* tDroneRackG_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 43;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDroneRack* rack = new tDroneRack(param_1, &arg);
	rack->vfunction12(37);
	rack->vfunction61(20);
	rack->vfunction92(72);
	rack->vfunction94(3, -1);
	rack->field_4b4 = 1.0f;
	rack->field_4b8 = g_0079e0d0[6];
	rack->fn_004db152();
	return rack;
}
