// Unit:      unsorted/tA3WeaponButton_004D6863.cpp
// Functions: 0x004d6863 to 0x004d68ec, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tVarImageBtn.h"
#include "unsorted/tA3WeaponButton.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/c_0046aa10_msg.h"

// Button 0 passes the weapon 12 or 13, by field_234; buttons 1 to 4 post message 0x10055, or
// 0x10056 while the button's value (field_238) is set.
// HYPOTHESIS: the weapon's field_f0 is its system index; the weapons' start at 0x31.
// FUNCTION: STARFLEETOP 0x004d6863
void tA3WeaponButton::fn_004d6863( int n )
{
	if ( n == 0 )
	{
		if ( field_188 )
		{
			if ( field_234 == 0 )
				field_188->vfunction65( 12 );
			else if ( field_234 == 1 )
				field_188->vfunction65( 13 );
		}
	}
	else if ( n < 5 )
	{
		if ( field_188 )
		{
			c_0046aa10_message msg;
			msg.id = field_238[n] != 0 ? 0x10056 : 0x10055;
			msg.m_04 = n;
			msg.m_08 = field_188->field_f0 - 0x31;
			fn_0046aa2b( &msg );
		}
	}
}

// HYPOTHESIS: a class that adds nothing to tSystemButton; its constructor is inline in the factory.
class fn_004d68ec_object : public tSystemButton
{
public:
	fn_004d68ec_object() {}
	virtual ~fn_004d68ec_object();
};

// HYPOTHESIS: the factory of that class.
// FUNCTION: STARFLEETOP 0x004d68ec
fn_004d68ec_object *fn_004d68ec()
{
	return new fn_004d68ec_object;
}
