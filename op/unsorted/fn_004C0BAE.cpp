#include "unsorted/tGameSpeedBar.h"
#include "unsorted/tShipSpeedBar.h"
#include "unsorted/tTurnRateBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35ac, fn_004d35bf
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: a tMinMaxFloat global (0x009250a0) that the destructor tells the same step as
// its own value object; its name and owner are not known.
#include "unsorted/g_009250a0_Owner.h"
extern int g_0090bf08;	// HYPOTHESIS: the game speed setting, 1 to 11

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

// FUNCTION: STARFLEETOP 0x004c0c5f
tGameSpeedBar::tGameSpeedBar()
{
	fn_004d35ac( &g_009250a0_Owner::g_009250a0, "DesireGameSpeed" );
	g_009250a0_Owner::g_009250a0.vfunction6( 1.0f, 11.0f );
	g_009250a0_Owner::g_009250a0.vfunction3( g_0090bf08 );
	static tObject_0040ce21 report( "Rush Hour" );
	fn_004d35ac( &field_124, "GameSpeed" );
}

// FUNCTION: STARFLEETOP 0x004c0d28
// FUNCTION: STARFLEETOP 0x004c0d44
tGameSpeedBar::~tGameSpeedBar()
{
	field_124.fn_00671520();
	g_009250a0_Owner::g_009250a0.fn_00671520();
	fn_004d35bf( "DesireGameSpeed", false );
}

// HYPOTHESIS: the return type, as for fn_004c0c2a.
// FUNCTION: STARFLEETOP 0x004c0dbc
tTurnRateBar *fn_004c0dbc()
{
	return new tTurnRateBar;
}

// The adjustor thunk of tShipSpeedBar's deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c15a7 ??_EtShipSpeedBar@@WOE@AEPAXI@Z

// The adjustor thunk of tGameSpeedBar's deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c15bd ??_EtGameSpeedBar@@WOE@AEPAXI@Z
