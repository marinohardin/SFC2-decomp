#include "unsorted/tA3WeaponButton.h"

// FUNCTION: STARFLEETOP 0x004d6033
tA3WeaponButton::tA3WeaponButton()
{
	field_1fc = 0;
	field_200 = 0;
	for (int i = 0; i < 10; i++)
	{
		field_204[i] = 0;
	}
	field_22c = false;
	field_230 = 0;
}

// FUNCTION: STARFLEETOP 0x004d683d
void tA3WeaponButton::fn_004d683d(int param_1, int param_2)
{
	field_238[param_1] = param_2;
	if (field_204[param_1])
	{
		field_204[param_1]->vfunction51(param_2);
	}
}
