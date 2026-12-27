#include "unsorted/tChargeRateBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35ac, fn_004d35bf
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tAICaptain.h"

// FUNCTION: STARFLEETOP 0x004c0fa3
tChargeRateBar::tChargeRateBar()
{
	fn_004d35ac( &field_124, "DesireChargeRate" );
	field_124.vfunction6( 0.1f, 5.0f );
	field_124.vfunction3( ( (tAIECMOfficer *)( (char *)&g_0090bed8 - 0x14 ) )->tAIECMOfficer::vfunction3_for_tExtraEnergyRequest() );
	fn_004d35ac( &field_148, "ChargeRate" );
	( (fn_004c45e5_value *)&field_148 )->vfunction2( field_124 );
}

// FUNCTION: STARFLEETOP 0x004c1069
// FUNCTION: STARFLEETOP 0x004c1085
tChargeRateBar::~tChargeRateBar()
{
	field_124.fn_00671520();
	field_148.fn_00671520();
	fn_004d35bf( "DesireChargeRate", false );
	fn_004d35bf( "ChargeRate", false );
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c157b ??_EtChargeRateBar@@WOE@AEPAXI@Z
