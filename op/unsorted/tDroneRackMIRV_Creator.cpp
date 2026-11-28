#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDroneRack.h"

// FUNCTION: STARFLEETOP 0x004dc0d4
tDroneRackMIRV_Creator::tDroneRackMIRV_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004dc0e6
char* tDroneRackMIRV_Creator::vfunction3()
{
	return g_00841ddc[41];
}

// FUNCTION: STARFLEETOP 0x004dc0ec
tBaseWeapon* tDroneRackMIRV_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 47;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDroneRack* rack = new tDroneRack(param_1, &arg);
	rack->vfunction12(41);
	rack->vfunction61(20);
	rack->vfunction92(72);
	rack->vfunction94(3, -1);
	rack->field_4b4 = 1.0f;
	rack->field_4b8 = g_0079e0d0[10];
	rack->fn_004db152();
	return rack;
}
