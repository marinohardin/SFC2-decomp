//	tPhaserAPanel.cpp: tPhaserAPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"

// Defined in unsorted/fn_004D3143.cpp; reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );

#include "unsorted/tPhaserAPanel.h"








// The panel's name, a pointer to a string.
extern const char *g_0084d1a0;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 18).
extern tPlayerShadow *g_00917cdc;

// FUNCTION: STARFLEETOP 0x00491032
tPhaserAPanel::tPhaserAPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d1a0;
	g_00917cdc->vfunction18( weapon );
	if( weapon->vfunction64() )
		fn_004d3564( "A6_PHASERA", "PhaserARadio", 2 );
	else
		fn_004d3564( "A6_PHASERA", "PhaserARadio", 1 );
	field_04 = weapon;
	static tObject_0040ce21 marker( "A6 phaserA" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004910cf _$E3

// FUNCTION: STARFLEETOP 0x004910d0
void tPhaserAPanel::vfunction5( int *p )
{
	if( *p == 0x100ad )
	{
		switch( fn_004d3551( (long)"A6_PHASERA", (long)"PhaserARadio" ) - 1 )	// the radio's values start at 1
		{
		case 0:
			{
				field_04->vfunction63();
				static tObject_0040ce21 offline( "A6 phaserA offline" );
			}
			break;
		case 1:
			{
				vfunction2( 1 );
				field_04->vfunction62();
				static tObject_0040ce21 online( "A6 phaserA online" );
			}
			break;
		}
	}
}

// The exit destructor of `online`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491170 _$E6

// The exit destructor of `offline`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491171 _$E5

// FUNCTION: STARFLEETOP 0x00491172
void tPhaserAPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "phaserAgauge2" );
	case 1:
		fn_004d3340( "phaserAgauge3" );
	case 2:
		fn_004d3340( "phaserAgauge4" );
	}
}
