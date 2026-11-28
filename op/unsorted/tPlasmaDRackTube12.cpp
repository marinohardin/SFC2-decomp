#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPlasmaDRackTube.h"

// FUNCTION: STARFLEETOP 0x004ea4ed
tPlasmaDRackTube12::tPlasmaDRackTube12()
{
}

// FUNCTION: STARFLEETOP 0x004ea4ff
char* tPlasmaDRackTube12::vfunction3()
{
	return g_00841ddc[18];
}

// FUNCTION: STARFLEETOP 0x004ea505
tBaseWeapon* tPlasmaDRackTube12::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 5;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 175;
	tPlasmaDRackTube* w = new tPlasmaDRackTube(param_1, &arg);
	w->vfunction12(18);
	w->vfunction61(25);
	w->vfunction92(30);
	w->vfunction94(4, -1);
	w->vfunction145(param_2);
	return w;
}
