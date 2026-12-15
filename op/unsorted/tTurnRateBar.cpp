#include "unsorted/tTurnRateBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// FUNCTION: STARFLEETOP 0x004c0eb7
// FUNCTION: STARFLEETOP 0x004c0ed3
tTurnRateBar::~tTurnRateBar()
{
	field_124.fn_00671520();
	field_140.fn_00671520();
	fn_004d35bf( "DesireTurnRate", false );
	fn_004d35bf( "TurnRate", false );
}
