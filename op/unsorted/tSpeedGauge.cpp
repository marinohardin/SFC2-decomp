#include "unsorted/tSpeedGauge.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf
#include "Tiger/tclock.h"	// aClockPart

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

// HYPOTHESIS: slot 1 of the value object takes a float here; 0x0043e642 passes an int to the
// same slot, so this view gives it a float.
class fn_004c45e5_value
{
public:
	virtual void vfunction1();
	virtual void vfunction2( float param_1 );	// slot 1
};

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
