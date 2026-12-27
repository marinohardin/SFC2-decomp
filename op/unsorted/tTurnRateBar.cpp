#include "unsorted/tTurnRateBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35ac, fn_004d35bf
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tAICaptain.h"

// FUNCTION: STARFLEETOP 0x004c0df1
tTurnRateBar::tTurnRateBar()
{
	fn_004d35ac( &field_140, "DesireTurnRate" );
	field_140.vfunction6( 0.1f, 5.0f );
	field_140.vfunction3( ( (tAITractorOfficer *)( (char *)&g_0090bed8 - 0x14 ) )->tAITractorOfficer::vfunction6_for_tExtraEnergyRequest() );
	fn_004d35ac( &field_124, "TurnRate" );
	( (fn_004c45e5_value *)&field_124 )->vfunction2( field_140 );
}

// FUNCTION: STARFLEETOP 0x004c0eb7
// FUNCTION: STARFLEETOP 0x004c0ed3
tTurnRateBar::~tTurnRateBar()
{
	field_124.fn_00671520();
	field_140.fn_00671520();
	fn_004d35bf( "DesireTurnRate", false );
	fn_004d35bf( "TurnRate", false );
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c1570 ??_EtTurnRateBar@@WOE@AEPAXI@Z
