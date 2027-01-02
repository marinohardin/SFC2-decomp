//	tPhaserPanel.cpp: tPhaserPanel, the area 6 panel of a phaser.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tObject_0040ce21.h"

// The panel's name.
extern const char *g_0084d15c;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 10).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tPhaserPanel.h"






// FUNCTION: STARFLEETOP 0x00490900
tPhaserPanel::tPhaserPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d15c;
	if( weapon->vfunction64() )
		fn_004d3564( "A6_PHASER", "PhaserRadio", 2 );
	else
		fn_004d3564( "A6_PHASER", "PhaserRadio", 1 );
	field_04 = weapon;
	g_00917cdc->vfunction11( weapon );
	static tObject_0040ce21 marker( "A6 phaser" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049099d _$E3

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x0049099e
void tPhaserPanel::vfunction5( int *p )
{
	if( *p != 0x100a6 )
		return;
	// The radio's values start at 1.
	switch( fn_004d3551( (long)"A6_PHASER", (long)"PhaserRadio" ) - 1 )
	{
	case 0:
	{
		field_04->vfunction63();
		static tObject_0040ce21 marker( "A6 phaser offline" );
		break;
	}
	case 1:
	{
		vfunction2( 1 );
		field_04->vfunction62();
		static tObject_0040ce21 marker( "A6 phaser online" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00490a3e _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00490a3f _$E5
