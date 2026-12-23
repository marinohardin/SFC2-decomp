// Unit:      unsorted/tGauge.cpp
// Functions: 0x004c3ffe to 0x004c4347, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGauge.h"
#include "unsorted/tObject_0040ce21.h"

// FUNCTION: STARFLEETOP 0x004c3e89
tGauge::tGauge()
{
	field_94 = 0.0f;
	field_98 = 0.0f;
	field_9c = 0.0f;
	field_a4 = 0;
	field_a0 = 0;
	field_a8 = 0x80037000;
}

// FUNCTION: STARFLEETOP 0x004c3ffe
void tGauge::vfunction1( long param_1 )
{
	static tObject_0040ce21 marker( "measuring..." );
	switch ( param_1 )
	{
	case 1:
		vfunction15( false );
		vfunction42();
		break;
	case 2:
		vfunction41( 0.0f );
		fn_004c40f4( 0.0f );
		vfunction15( true );
		break;
	case 3:
		vfunction42();
		break;
	}
}
