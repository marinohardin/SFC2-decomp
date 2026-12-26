#include "unsorted/tSpeedGauge.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf
#include "Tiger/tclock.h"	// aClockPart
#include "unsorted/tSurface.h"

// FUNCTION: STARFLEETOP 0x004c447f
tSpeedGauge::tSpeedGauge()
{
	field_40 |= 8;
	fn_004d35ac( &field_c8, "PlayerShipSpeed" );
}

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

// fn_004c45e5_value is in unsorted/tValueBase.h.







// FUNCTION: STARFLEETOP 0x004c45e5
void tSpeedGauge::vfunction42()
{
	tGauge::vfunction42();
	( (fn_004c45e5_value *)&field_c8 )->vfunction2( field_94 );
}

// FUNCTION: STARFLEETOP 0x004c4608
void tSpeedGauge::vfunction30()
{
	if ( g_009251a4 == true )
	{
		double now = aClockPart->mGetMicroseconds();
		if ( now > tFlasher::field_10 )
		{
			field_9 = field_9 != 1;
			tFlasher::field_10 = now + 1000000.0;
			fn_0045f4c2();
		}
	}
	else if ( !field_9 )
	{
		field_9 = 1;
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004c46df
void tSpeedGauge::vfunction8( const tRect *area )
{
	if ( field_9 )
		tGauge::vfunction8( area );
	else if ( field_14 && area && field_4C )
		field_14->fn_00675280( (c_tScrollBar_FieldA8 *)field_4C, field_3C.x, field_3C.y, area, 0, 1 );
}

// The adjustor thunks of the deleting destructor, in the other bases' vftables.
// FUNCTION: STARFLEETOP 0x004c4c6e ??_EtSpeedGauge@@WGE@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004c4c76 ??_EtSpeedGauge@@WLA@AEPAXI@Z
