//	tWeaponButtonBase.cpp: the shared base of the weapon buttons.
// Evidence:  class (RTTI: tWeaponButtonBase; original file unknown)

#include "unsorted/tA3WeaponButton.h"

// FUNCTION: STARFLEETOP 0x004d56e5
void tWeaponButtonBase::vfunction60( bool state )
{
	if (field_1c4 != state)
	{
		field_1c4 = state;
		if (field_1d0 != 0)
			fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d5706
void tWeaponButtonBase::vfunction57( int index, float value )
{
	if (value != field_1a4[index])
	{
		field_1a4[index] = value;
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d5887
void tWeaponButtonBase::vfunction59( float value )
{
	if (value != field_1b8)
	{
		field_1b8 = value;
		fn_0045f4c2();
	}
}
