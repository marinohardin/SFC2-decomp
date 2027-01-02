//	tDisruptorPanel.cpp: tDisruptorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tPlayerShadow.h"

// HYPOTHESIS: the panel's name, a pointer to "A6_DISRUPTOR" (as tFusionPanel's g_0084d178).
extern const char *g_0084d168;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 4).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tDisruptorPanel.h"








// FUNCTION: STARFLEETOP 0x0048fb8d
tDisruptorPanel::tDisruptorPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d168;
	g_00917cdc->vfunction5( weapon );
	field_04 = weapon;
	int mode = weapon->vfunction64() ? ( weapon->vfunction66() == 1 ) + 1 : 0;
	fn_004d3564( "A6_DISRUPTOR", "DisruptRadio", mode + 1 );
}

// FUNCTION: STARFLEETOP 0x0048fc12
void tDisruptorPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "A6_Disruptor_Gauge_2" );
	case 1:
		fn_004d3340( "A6_Disruptor_Gauge_3" );
	case 2:
		fn_004d3340( "A6_Disruptor_Gauge_4" );
	}
}

// FUNCTION: STARFLEETOP 0x0048fc4b
void tDisruptorPanel::vfunction5( int *p )
{
	if( *p != 0x1009c )
		return;
	switch( fn_004d3551( (long)"A6_DISRUPTOR", (long)"DisruptRadio" ) )
	{
	case 1:
	{
		field_04->vfunction63();
		static tObject_0040ce21 marker( "A6 disruptor offline" );
		break;
	}
	case 2:
	{
		field_04->vfunction62();
		vfunction2( 2 );
		field_04->vfunction65( 0 );
		static tObject_0040ce21 marker( "A6 disruptor online" );
		break;
	}
	case 3:
	{
		field_04->vfunction62();
		vfunction2( 2 );
		field_04->vfunction65( 1 );
		static tObject_0040ce21 marker( "A6 disruptor overload" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0048fd4b _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0048fd4c _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0048fd4d _$E3
