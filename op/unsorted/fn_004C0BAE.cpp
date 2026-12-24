#include "unsorted/tGameSpeedBar.h"
#include "unsorted/tShipSpeedBar.h"
#include "unsorted/tTurnRateBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// HYPOTHESIS: a tMinMaxFloat global (0x009250a0) that the destructor tells the same step as
// its own value object; its name and owner are not known.
extern tMinMaxFloat g_009250a0;

// HYPOTHESIS: the return type, as for fn_004c0c2a.
// FUNCTION: STARFLEETOP 0x004c0bae
tShipSpeedBar *fn_004c0bae()
{
	return new tShipSpeedBar;
}

// FUNCTION: STARFLEETOP 0x004c0bf9
// FUNCTION: STARFLEETOP 0x004c0c15
tShipSpeedBar::~tShipSpeedBar()
{
}

// HYPOTHESIS: the return type; the object pointer is left in eax on both paths.
// FUNCTION: STARFLEETOP 0x004c0c2a
tGameSpeedBar *fn_004c0c2a()
{
	return new tGameSpeedBar;
}

// FUNCTION: STARFLEETOP 0x004c0d28
// FUNCTION: STARFLEETOP 0x004c0d44
tGameSpeedBar::~tGameSpeedBar()
{
	field_124.fn_00671520();
	g_009250a0.fn_00671520();
	fn_004d35bf( "DesireGameSpeed", false );
}

// HYPOTHESIS: the return type, as for fn_004c0c2a.
// FUNCTION: STARFLEETOP 0x004c0dbc
tTurnRateBar *fn_004c0dbc()
{
	return new tTurnRateBar;
}
