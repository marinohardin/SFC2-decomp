#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tHellbore.h"

// FUNCTION: STARFLEETOP 0x004e1463
tStandard_Hellbore_Fighter_Creator::tStandard_Hellbore_Fighter_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e1475
char* tStandard_Hellbore_Fighter_Creator::vfunction3()
{
	return g_00841ddc[12];
}

// FUNCTION: STARFLEETOP 0x004e147b
tBaseWeapon* tStandard_Hellbore_Fighter_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 22;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 400;
	tHellbore* w = new tHellbore(param_1, &arg);
	w->vfunction12(12);
	w->vfunction61(25);
	w->vfunction92(120);
	w->vfunction94(15, -1);
	w->vfunction57((arg.field_08 + 1) << 7);
	w->vfunction55((arg.field_08 + 1) << 7);
	w->vfunction145(param_2);
	w->vfunction74(5000.0f, 0.75f);
	return w;
}
