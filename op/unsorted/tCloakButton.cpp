//	tCloakButton.cpp: tCloakButton (original file unknown).

#include "unsorted/tCloakButton.h"

// HYPOTHESIS: a flag holding whether the cloak button flashes; 0x004ca839 compares it.
extern bool g_009254f5;

// FUNCTION: STARFLEETOP 0x004ca6ac
void tCloakButton::vfunction2( bool on )
{
	g_009254f5 = on;
	tFlasher::vfunction2( on );
}

// FUNCTION: STARFLEETOP 0x004ca810
void tCloakButton::vfunction8( const tRect *area )
{
	tValueBtn::vfunction8( area );
	// MATCH-ONLY: the cast; RTTI makes tButton a tControl, but tValueBtn.h declares it on
	// tVisObject, so the state is reached through tControl.
	field_198.fn_004cca05( field_14, area, &field_34, ((tControl *)(tVisObject *)this)->field_70 );
}

// FUNCTION: STARFLEETOP 0x004ca839
void tCloakButton::vfunction30()
{
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	int image = 0;
	if ( field_8 != g_009254f5 )
		tFlasher::vfunction2( g_009254f5 );
	if ( fn_004ca1e5( &field_144, &image, field_70, true ) )
		fn_006849d0( image );
}
