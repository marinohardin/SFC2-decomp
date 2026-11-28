#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tTRBeam.h"

// FUNCTION: STARFLEETOP 0x004ebac9
tTRBeamHeavy_Creator::tTRBeamHeavy_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004ebadb
char* tTRBeamHeavy_Creator::vfunction3()
{
	return g_00841ddc[28];
}

// FUNCTION: STARFLEETOP 0x004ebae1
tBaseWeapon* tTRBeamHeavy_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 34;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 300;
	tTRBeam* w = new tTRBeam(param_1, &arg);
	w->vfunction12(28);
	w->vfunction61(30);
	w->vfunction92(200);
	w->vfunction94(8, -1);
	return w;
}
