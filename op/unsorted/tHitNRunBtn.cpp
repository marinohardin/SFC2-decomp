// Unit:      unsorted/tHitNRunBtn.cpp
// Functions: 0x004d6a84 to 0x004d6adb, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHitNRunBtn.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tSecurityOfficerSystem.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004d6a84
tHitNRunBtn::tHitNRunBtn()
{
	field_184 = 4;
}

// FUNCTION: STARFLEETOP 0x004d6aaa
// FUNCTION: STARFLEETOP 0x004d6ac6
tHitNRunBtn::~tHitNRunBtn()
{
}

// FUNCTION: STARFLEETOP 0x004d6adb
void tHitNRunBtn::vfunction43( tPoint pt )
{
	field_74.fn_0067f090( (tVisGroup *)this, 2, 0 );
	field_17c = true;
	tControl::vfunction18();
	vfunction42();
	if( field_180 )
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
		if( ship )
		{
			tSecurityOfficerSystem *security = ship->field_ad4->vfunction77();
			if( security )
				security->fn_0043ca2b( (int)field_180 );
		}
	}
}

// The adjustor thunk of the deleting destructor, in the other base's vftable.
// FUNCTION: STARFLEETOP 0x004d6e89 ??_EtHitNRunBtn@@WBBA@AEPAXI@Z
