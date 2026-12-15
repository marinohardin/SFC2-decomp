#include "unsorted/tAmbientLightBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// FUNCTION: STARFLEETOP 0x004c0b03
// FUNCTION: STARFLEETOP 0x004c0b1f
tAmbientLightBar::~tAmbientLightBar()
{
	field_124.fn_00671520();
	fn_004d35bf( "AmbientLight", false );
	fn_004d35bf( "AmbientLightDigitalDisplay", false );
}
