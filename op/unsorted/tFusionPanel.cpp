//	tFusionPanel.cpp: tFusionPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"

// HYPOTHESIS: the panel's name, a pointer to "A6_FUSION" (as tPPDPanel's g_0084d174).
extern const char *g_0084d178;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 6).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tFusionPanel.h"








// FUNCTION: STARFLEETOP 0x004902ed
tFusionPanel::tFusionPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d178;
	g_00917cdc->vfunction7( weapon );
	field_04 = weapon;
	if( weapon->vfunction64() )
	{
		char m = weapon->vfunction66();
		if( m == 1 )
			fn_004d3564( "A6_FUSION", "FusionRadio", 3 );
		else if( m == 7 )
			fn_004d3564( "A6_FUSION", "FusionRadio", 4 );
		else
			fn_004d3564( "A6_FUSION", "FusionRadio", 2 );
	}
	else
		fn_004d3564( "A6_FUSION", "FusionRadio", 1 );
}



// FUNCTION: STARFLEETOP 0x0049037a
void tFusionPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "fusiongauge2" );
	case 1:
		fn_004d3340( "fusiongauge3" );
	case 2:
		fn_004d3340( "fusiongauge4" );
	}
}

#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x004903b3
void tFusionPanel::vfunction5( int *p )
{
	if( *p != 0x100a3 )
		return;
	switch( fn_004d3551( (long)"A6_FUSION", (long)"FusionRadio" ) )
	{
	case 1:
	{
		field_04->vfunction63();
		static tObject_0040ce21 marker( "A6 fusion offline" );
		break;
	}
	case 2:
	{
		vfunction2( 2 );
		field_04->vfunction62();
		field_04->vfunction65( 0 );
		static tObject_0040ce21 marker( "A6 fusion online" );
		break;
	}
	case 3:
	{
		vfunction2( 2 );
		field_04->vfunction62();
		field_04->vfunction65( 1 );
		static tObject_0040ce21 marker( "A6 fusion overload" );
		break;
	}
	case 4:
	{
		vfunction2( 2 );
		field_04->vfunction62();
		field_04->vfunction65( 7 );
		static tObject_0040ce21 marker( "A6 fusion suicide overload" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00490508 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00490509 _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049050a _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049050b _$E3
