#include "unsorted/tSpeedGauge.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// FUNCTION: STARFLEETOP 0x004c4537
// FUNCTION: STARFLEETOP 0x004c4553
tSpeedGauge::~tSpeedGauge()
{
	fn_004d35bf( "PlayerShipSpeed", false );
}
