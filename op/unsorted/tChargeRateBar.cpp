#include "unsorted/tChargeRateBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// FUNCTION: STARFLEETOP 0x004c1069
// FUNCTION: STARFLEETOP 0x004c1085
tChargeRateBar::~tChargeRateBar()
{
	field_124.fn_00671520();
	field_148.fn_00671520();
	fn_004d35bf( "DesireChargeRate", false );
	fn_004d35bf( "ChargeRate", false );
}
