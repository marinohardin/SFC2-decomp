//	tESGLancePanel.cpp: tESGLancePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"

// The panel's name.
extern const char *g_0084d1b0;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 19).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tESGLancePanel.h"







long fn_004d3551( long arg1, long arg2 );
// FUNCTION: STARFLEETOP 0x00491324
tESGLancePanel::tESGLancePanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d1b0;
	g_00917cdc->vfunction20( weapon );
	if( weapon->vfunction64() )
		fn_004d3564( "A6_ESGLANCE", "ESGLanceRadio", 2 );
	else
		fn_004d3564( "A6_ESGLANCE", "ESGLanceRadio", 1 );
	field_04 = weapon;
	static tObject_0040ce21 marker( "A6 ESGLance" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004913c1 _$E3

// FUNCTION: STARFLEETOP 0x004913c2
void tESGLancePanel::vfunction5( int *p )
{
	if( *p != 0x100b1 )
		return;
	switch( fn_004d3551( (long)"A6_ESGLANCE", (long)"ESGLanceRadio" ) - 1 )
	{
	case 0:
	{
		field_04->vfunction63();
		static tObject_0040ce21 marker( "A6 ESGLance offline" );
		break;
	}
	case 1:
	{
		vfunction2( 1 );
		field_04->vfunction62();
		static tObject_0040ce21 marker( "A6 ESGLance online" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491462 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491463 _$E5

// FUNCTION: STARFLEETOP 0x00491464
void tESGLancePanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "ESGLancegauge2" );
	case 1:
		fn_004d3340( "ESGLancegauge3" );
	case 2:
		fn_004d3340( "ESGLancegauge4" );
	}
}
