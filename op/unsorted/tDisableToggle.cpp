#include "unsorted/tControl.h"
#include "unsorted/tDisableToggle.h"

// FUNCTION: STARFLEETOP 0x004c93a4
// FUNCTION: STARFLEETOP 0x004c93c0
tDisableToggle::~tDisableToggle()
{
}

// FUNCTION: STARFLEETOP 0x004c9510
void tDisableToggle::vfunction8( const tRect *area )
{
	const tRect *rect = area;
	tValueBtn::vfunction8( rect );
	// MATCH-ONLY: the cast, as in tPushToggle.
	int state;
	if ( field_1e0 == 0 )
		state = ((tControl *)(tVisObject *)this)->field_70;
	else
		state = 0;
	field_1e4.fn_004cca05( field_14, rect, &field_34, state );
}
