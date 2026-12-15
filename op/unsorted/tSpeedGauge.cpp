#include "unsorted/tSpeedGauge.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// FUNCTION: STARFLEETOP 0x004c4537
// FUNCTION: STARFLEETOP 0x004c4553
tSpeedGauge::~tSpeedGauge()
{
	fn_004d35bf( "PlayerShipSpeed", false );
}

// HYPOTHESIS: a flag the speed gauge's flashing sets; no other use read yet.
extern bool g_009251a4;

// FUNCTION: STARFLEETOP 0x004c45d3
void tSpeedGauge::vfunction2( bool on )
{
	g_009251a4 = on;
	tFlasher::vfunction2( on );
}
