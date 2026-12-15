#include "unsorted/tGameSpeedBar.h"
#include "unsorted/tShipSpeedBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// HYPOTHESIS: a tMinMaxFloat global (0x009250a0) that the destructor tells the same step as
// its own value object; its name and owner are not known.
extern tMinMaxFloat g_009250a0;

// FUNCTION: STARFLEETOP 0x004c0bf9
// FUNCTION: STARFLEETOP 0x004c0c15
tShipSpeedBar::~tShipSpeedBar()
{
}

// FUNCTION: STARFLEETOP 0x004c0d28
// FUNCTION: STARFLEETOP 0x004c0d44
tGameSpeedBar::~tGameSpeedBar()
{
	field_124.fn_00671520();
	g_009250a0.fn_00671520();
	fn_004d35bf( "DesireGameSpeed", false );
}
