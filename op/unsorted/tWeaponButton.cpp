//	tWeaponButton.cpp: tWeaponButton.
// Evidence:  class (RTTI: tWeaponButton; original file unknown)

#include "unsorted/tWeaponButton.h"

// FUNCTION: STARFLEETOP 0x004d5cc7
void tWeaponButton::vfunction48( int arg )
{
	tWeaponButtonBase::vfunction48( arg );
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
	}
	if (arg != 0 && field_204 != 0)
	{
		tRect area;
		area.left = field_3C.x - field_204->field_04;
		area.top = field_3C.y - field_204->field_06;
		area.right = area.left + field_204->field_00;
		area.bottom = area.top + field_204->field_02;
		field_34.fn_004c000f( &area );
		fn_0045f4c2();
	}
}
