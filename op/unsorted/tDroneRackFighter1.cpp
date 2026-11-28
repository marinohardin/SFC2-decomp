#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDroneRack.h"

// FUNCTION: STARFLEETOP 0x004dbee6
tDroneRackFighter1::tDroneRackFighter1()
{
}

// FUNCTION: STARFLEETOP 0x004dbef8
char* tDroneRackFighter1::vfunction3()
{
	return g_00841ddc[39];
}

// FUNCTION: STARFLEETOP 0x004dbefe
tBaseWeapon* tDroneRackFighter1::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 45;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 150;
	tDroneRack* rack = new tDroneRack(param_1, &arg);
	rack->vfunction12(39);
	rack->vfunction61(20);
	rack->vfunction92(72);
	rack->vfunction94(3, -1);
	rack->field_4b4 = 0.5f;
	rack->field_4b8 = 1;
	rack->fn_004db152();
	rack->vfunction145(param_2);
	return rack;
}
