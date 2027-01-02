//	tPhaserBPanel.cpp: tPhaserBPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

#include "unsorted/tPhaserBPanel.h"








// The panel's name, a pointer to a string.
extern const char *g_0084d1a4;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 18).
extern tPlayerShadow *g_00917cdc;

// FUNCTION: STARFLEETOP 0x004911ab
tPhaserBPanel::tPhaserBPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d1a4;
	g_00917cdc->vfunction19( weapon );
	if( weapon->vfunction64() )
		fn_004d3564( "A6_PHASERB", "PhaserBRadio", 2 );
	else
		fn_004d3564( "A6_PHASERB", "PhaserBRadio", 1 );
	field_04 = weapon;
	static tObject_0040ce21 marker( "A6 phaserB" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491248 _$E3

// FUNCTION: STARFLEETOP 0x00491249
void tPhaserBPanel::vfunction5( int *p )
{
	if( *p != 0x100ae )
		return;
	int mode = fn_004d3551( (long)"A6_PHASERB", (long)"PhaserBRadio" ) - 1;
	switch( mode )
	{
	case 0:
		{
			field_04->vfunction63();
			static tObject_0040ce21 marker( "A6 phaserB offline" );
		}
		break;
	case 1:
		{
			vfunction2( 1 );
			field_04->vfunction62();
			static tObject_0040ce21 marker( "A6 phaserB online" );
		}
		break;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004912e9 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004912ea _$E5

// FUNCTION: STARFLEETOP 0x004912eb
void tPhaserBPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "phaserBgauge2" );
	case 1:
		fn_004d3340( "phaserBgauge3" );
	case 2:
		fn_004d3340( "phaserBgauge4" );
	}
}
