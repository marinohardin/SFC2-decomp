#include "unsorted/tPowerGauge.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// FUNCTION: STARFLEETOP 0x004c475c
tPowerGauge::tPowerGauge()
{
	// HYPOTHESIS: the name at 0x0084f5ec, as in the destructor.
	fn_004d35ac( &field_ac, "PlayerShipPower" );
}

// FUNCTION: STARFLEETOP 0x004c47b8
// FUNCTION: STARFLEETOP 0x004c47d4
tPowerGauge::~tPowerGauge()
{
	// HYPOTHESIS: the name at 0x0084f5ec is not read from the exe; "PlayerShipPower" is a guess
	// by analogy with tSpeedGauge's "PlayerShipSpeed" (the verifier does not check the text).
	fn_004d35bf( "PlayerShipPower", false );
}
