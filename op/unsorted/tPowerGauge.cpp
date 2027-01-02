#include "unsorted/tPowerGauge.h"
#include "unsorted/tSystemGauge.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf
#include "unsorted/tObject_0040ce21.h"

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

// FUNCTION: STARFLEETOP 0x004c4838
void tPowerGauge::vfunction42()
{
	tGauge::vfunction42();
	( (fn_004c45e5_value *)&field_ac )->vfunction2( field_94 );
	// HYPOTHESIS: a one-time named marker object; the class's real name is not known.
	static tObject_0040ce21 marker( "power plant blows up" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004c4885 _$E3

// HYPOTHESIS: the factory of tSystemGauge (the object is 0xc8 bytes).
// FUNCTION: STARFLEETOP 0x004c4886
tSystemGauge* fn_004c4886()
{
	return new tSystemGauge;
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c4c81 ??_EtPowerGauge@@WGE@AEPAXI@Z
