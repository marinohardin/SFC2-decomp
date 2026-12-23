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

// FUNCTION: STARFLEETOP 0x004d608d
void tA3WeaponButton::vfunction48( int arg )
{
	if (field_194 == 1 && field_184 != 1)
	{
		field_194 = 0;
		fn_0045f4c2();
	}
	tWeaponButtonBase::vfunction48(arg);
	if (field_184 == 1)
	{
		if ((field_1bc > 0.8 && !field_17c) || field_1bc == 1.0)
		{
			vfunction49(true);
			field_190 = 13;
		}
		else
		{
			vfunction49(false);
			field_190 = 0;
		}
	}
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
