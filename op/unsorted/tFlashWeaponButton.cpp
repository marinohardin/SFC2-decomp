// Unit:      unsorted/tFlashWeaponButton.cpp
// Functions: 0x004c9de1 to 0x004c9e5b, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFlashWeaponButton.h"
#include "unsorted/tSurface.h"

// FUNCTION: STARFLEETOP 0x004c9de1
void tFlashWeaponButton::vfunction30()
{
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	int image = 0;
	if ( fn_004ca1e5( &field_144, &image, field_70, true ) )
		fn_006849d0( image );
}

// FUNCTION: STARFLEETOP 0x004c9e28
void tFlashWeaponButton::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the original calls through the tFlasher part at +0x208 without the base
	// conversion's null check, as tFlashVarButton::vfunction43 does.
	tFlasher *flasher = (tFlasher *)((char *)&this->tFlasher::field_8 - 8);
	flasher->vfunction2( false );
	tVariableBtn::vfunction43( pt );
}

// FUNCTION: STARFLEETOP 0x004c9e5b
void tFlashWeaponButton::vfunction8( const tRect *area )
{
	if ( !field_17c && field_14 && area )
	{
		if ( field_8 )
		{
			tObjBase::vfunction8( area );
			if ( field_1cc )
				field_14->fn_00675280( field_1cc, field_3C.x, field_3C.y, area, 0, 1 );
		}
		else
			tWeaponButton::vfunction8( area );
	}
	else if ( field_17c == true )
		tControl::vfunction18();
}
