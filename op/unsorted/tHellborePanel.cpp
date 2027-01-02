//	tHellborePanel.cpp: tHellborePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: points at "A6_HELLBORE", the panel's name.
extern const char *g_0084d17c;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 10).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tHellborePanel.h"








// FUNCTION: STARFLEETOP 0x0049050c
tHellborePanel::tHellborePanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d17c;
	g_00917cdc->vfunction8( weapon );
	field_04 = weapon;
	if( weapon->vfunction64() )
	{
		if( weapon->vfunction66() == 1 )
			fn_004d3564( "A6_HELLBORE", "HellboreRadio", 3 );
		else
			fn_004d3564( "A6_HELLBORE", "HellboreRadio", 2 );
	}
	else
		fn_004d3564( "A6_HELLBORE", "HellboreRadio", 1 );
	static tObject_0040ce21 marker( "A6 hellbore" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004905bb _$E3

// FUNCTION: STARFLEETOP 0x004905bc
void tHellborePanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "hellgauge2" );
	case 1:
		fn_004d3340( "hellgauge3" );
	case 2:
		fn_004d3340( "hellgauge4" );
	}
}

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x004905f5
void tHellborePanel::vfunction5( int *p )
{
	if( *p != 0x100a4 )
		return;
	switch( fn_004d3551( (long)"A6_HELLBORE", (long)"HellboreRadio" ) )
	{
	case 1:
	{
		field_04->vfunction63();
		static tObject_0040ce21 marker( "A6 hellbore offline" );
		break;
	}
	case 2:
	{
		vfunction2( 2 );
		field_04->vfunction62();
		field_04->vfunction65( 0 );
		static tObject_0040ce21 marker( "A6 hellbore online" );
		break;
	}
	case 3:
	{
		vfunction2( 2 );
		field_04->vfunction62();
		field_04->vfunction65( 1 );
		static tObject_0040ce21 marker( "A6 hellbore overload" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004906f5 _$E7

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004906f6 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004906f7 _$E5
