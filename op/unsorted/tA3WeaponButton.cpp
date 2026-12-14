#include "unsorted/tA3WeaponButton.h"

// FUNCTION: STARFLEETOP 0x004d683d
void tA3WeaponButton::fn_004d683d(int param_1, int param_2)
{
	field_238[param_1] = param_2;
	if (field_204[param_1])
	{
		field_204[param_1]->vfunction51(param_2);
	}
}
