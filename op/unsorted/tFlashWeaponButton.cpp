// Unit:      unsorted/tFlashWeaponButton.cpp
// Functions: 0x004c9de1 to 0x004c9e5b, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFlashWeaponButton.h"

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
