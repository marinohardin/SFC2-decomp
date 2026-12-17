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

// FUNCTION: STARFLEETOP 0x004d572f
void tWeaponButtonBase::vfunction58( float value )
{
	if (value != field_1bc)
	{
		field_1bc = value;
		fn_0045f4c2();
	}
	if (field_184 == 1)
	{
		if ((field_1bc > 0.8 && !field_17c) || field_1bc == 1.0)
		{
			vfunction49( true );
			field_190 = 0xd;
		}
		else
		{
			vfunction49( false );
			field_190 = 0;
		}
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d57ba
void tWeaponButtonBase::vfunction54( int n )
{
	int old = field_190;
	if ((n != old && field_184 != 1) || field_194 == 1)
	{
		if (field_194)
			field_194 = 0;
		field_190 = n;
		if (n > 7 || field_198 == -1)
		{
			vfunction49( true );
		}
		else
		{
			vfunction49( false );
			if (field_198 >= 0x2c && field_198 <= 0x32)
			{
				if ((old > 6 && field_190 <= 6) || (old > 4 && field_190 <= 4))
					vfunction61();
			}
			else if (field_198 >= 0xd && field_198 <= 0x11)
			{
				if (old > 7 || (old > 6 && field_190 <= 6))
					vfunction61();
			}
			else if (old > 7)
			{
				vfunction61();
			}
		}
	}
	fn_0045f4c2();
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
