#include "unsorted/tSystemGauge.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tTransporterGauge.h"

// FUNCTION: STARFLEETOP 0x004c48bb
tSystemGauge::tSystemGauge()
{
	fn_004d35ac( &field_ac, "PlayerShipSystem" );
}

// FUNCTION: STARFLEETOP 0x004c4917
// FUNCTION: STARFLEETOP 0x004c4933
tSystemGauge::~tSystemGauge()
{
	fn_004d35bf( "PlayerShipSystem", false );
}

// FUNCTION: STARFLEETOP 0x004c4997
void tSystemGauge::vfunction42()
{
	tGauge::vfunction42();
	( (fn_004c45e5_value *)&field_ac )->vfunction2( field_94 );
	static tObject_0040ce21 marker( "coca cola" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004c49e4 _$E3

// HYPOTHESIS: the factory registered as "TransGauge" (0x004cb14a).
// FUNCTION: STARFLEETOP 0x004c49e5
tVisObject *fn_004c49e5()
{
	return new tTransporterGauge;
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c4c89 ??_EtSystemGauge@@WGE@AEPAXI@Z
