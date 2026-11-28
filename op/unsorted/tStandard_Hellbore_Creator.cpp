#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tHellbore.h"

// FUNCTION: STARFLEETOP 0x004e1363
tStandard_Hellbore_Creator::tStandard_Hellbore_Creator()
{
}

// FUNCTION: STARFLEETOP 0x004e1375
char* tStandard_Hellbore_Creator::vfunction3()
{
	return g_00841ddc[11];
}

// FUNCTION: STARFLEETOP 0x004e137b
tBaseWeapon* tStandard_Hellbore_Creator::vfunction2(int param_1, int param_2)
{
	fn_004e1e99_arg arg;
	arg.field_00 = 21;
	arg.field_08 = 0;
	arg.field_04 = 0;
	arg.field_0c = 400;
	tHellbore* w = new tHellbore(param_1, &arg);
	w->vfunction12(11);
	w->vfunction61(25);
	w->vfunction92(120);
	w->vfunction94(15, -1);
	w->vfunction57((arg.field_08 + 1) << 7);
	w->vfunction55((arg.field_08 + 1) << 7);
	w->vfunction145(param_2);
	return w;
}
