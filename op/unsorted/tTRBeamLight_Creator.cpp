#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tTRBeam.h"

// FUNCTION: STARFLEETOP 0x004eb9fa
tTRBeamLight_Creator::tTRBeamLight_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004eba0c
char* tTRBeamLight_Creator::vfunction3()
{
	return g_00841ddc[27];
}

// FUNCTION: STARFLEETOP 0x004eba12
tBaseWeapon* tTRBeamLight_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 33;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 200;
	tTRBeam* w = new tTRBeam(param_1, &arg);
	w->vfunction12(27);
	w->vfunction61(30);
	w->vfunction92(100);
	w->vfunction94(5, -1);
	return w;
}
