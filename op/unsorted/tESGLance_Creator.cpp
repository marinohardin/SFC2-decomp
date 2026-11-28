#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tESGLance.h"

// FUNCTION: STARFLEETOP 0x004de220
tESGLance_Creator::tESGLance_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004de232
char* tESGLance_Creator::vfunction3()
{
	return g_00841ddc[22];
}

// FUNCTION: STARFLEETOP 0x004de238
tBaseWeapon* tESGLance_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 31;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 200;
	tESGLance* w = new tESGLance(param_1, &arg);
	w->vfunction12(22);
	w->vfunction61(30);
	w->vfunction92(100);
	w->vfunction94(15, -1);
	return w;
}
