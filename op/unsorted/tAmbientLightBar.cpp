#include "unsorted/tAmbientLightBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf

// the ambient light level, clamped to 0..0.5 when read from the settings
extern float g_f0083e7ac;

// FUNCTION: STARFLEETOP 0x004c0a47
tAmbientLightBar::tAmbientLightBar()
{
	fn_004d35ac( &field_124, "AmbientLight" );
	field_124.vfunction6( 0.1f, 0.5f );
	field_124.vfunction3( g_f0083e7ac );
	fn_004d35ac( &field_148, "AmbientLightDigitalDisplay" );
	( (fn_004c45e5_value *)&field_148 )->vfunction2( field_124 );
}

// FUNCTION: STARFLEETOP 0x004c0b03
// FUNCTION: STARFLEETOP 0x004c0b1f
tAmbientLightBar::~tAmbientLightBar()
{
	field_124.fn_00671520();
	fn_004d35bf( "AmbientLight", false );
	fn_004d35bf( "AmbientLightDigitalDisplay", false );
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c1586 ??_EtAmbientLightBar@@WOE@AEPAXI@Z
