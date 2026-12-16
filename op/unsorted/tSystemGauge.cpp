#include "unsorted/tSystemGauge.h"
#include "unsorted/fn_004D3143.h"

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
