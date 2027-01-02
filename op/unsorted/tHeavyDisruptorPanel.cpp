//	tHeavyDisruptorPanel.cpp: tHeavyDisruptorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tPlayerShadow.h"

// The panel's name.
extern const char *g_0084d1a8;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 23).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tHeavyDisruptorPanel.h"









// FUNCTION: STARFLEETOP 0x00490d5c
tHeavyDisruptorPanel::tHeavyDisruptorPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d1a8;
	g_00917cdc->vfunction24( weapon );
	field_04 = weapon;
	fn_004d3564( "A6_DISRUPTORH", "DisruptHRadio", ( weapon->vfunction64() ? ( weapon->vfunction66() == 1 ) + 1 : 0 ) + 1 );
}

// FUNCTION: STARFLEETOP 0x00490de1
void tHeavyDisruptorPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "A6_DisruptorH_Gauge_2" );
	case 1:
		fn_004d3340( "A6_DisruptorH_Gauge_3" );
	case 2:
		fn_004d3340( "A6_DisruptorH_Gauge_4" );
	}
}

// FUNCTION: STARFLEETOP 0x00490e1a
void tHeavyDisruptorPanel::vfunction5( int *p )
{
	if( *p != 0x100af )
		return;
	switch( fn_004d3551( (long)"A6_DISRUPTORH", (long)"DisruptHRadio" ) )
	{
	case 1:
	{
		field_04->vfunction63();
		static tObject_0040ce21 marker( "A6 disruptorH offline" );
		break;
	}
	case 2:
	{
		field_04->vfunction62();
		vfunction2( 2 );
		field_04->vfunction65( 0 );
		static tObject_0040ce21 marker( "A6 disruptorH online" );
		break;
	}
	case 3:
	{
		field_04->vfunction62();
		vfunction2( 2 );
		field_04->vfunction65( 1 );
		static tObject_0040ce21 marker( "A6 disruptorH overload" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00490f1a _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00490f1b _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00490f1c _$E3
