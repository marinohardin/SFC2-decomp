//	tPlasmaPanel.cpp: tPlasmaPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"

// Points at "A6_PLASMA", the panel's name.
extern const char *g_0084d158;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 13).
extern tPlayerShadow *g_00917cdc;

// HYPOTHESIS: the radio's name for each panel, indexed by the byte at +0xc.
extern const char *g_0084d1f4[];

void fn_004d357b( long arg1, long arg2, long arg3 );

#include "unsorted/tPlasmaPanel.h"













// FUNCTION: STARFLEETOP 0x004916bc
tPlasmaPanel::tPlasmaPanel( tBaseWeapon *weapon )
{
	g_00917cdc->vfunction13( weapon );
	field_04 = weapon;
	if( weapon->vfunction13() == 0x11 )
		field_0c = 1;
	else
		field_0c = 0;
	field_08 = g_0084d158;
	fn_004917a9();
}

// FUNCTION: STARFLEETOP 0x00491726
void tPlasmaPanel::fn_00491726()
{
	if( field_08 )
	{
		fn_004d3331( field_08 );
		if( field_0c )
		{
			fn_004d3340( "PlasmaRadio" );
			fn_004d3331( "PlasmaIRadio" );
		}
		else
		{
			fn_004d3340( "PlasmaIRadio" );
			fn_004d3331( "PlasmaRadio" );
		}
		vfunction7();
	}
}

// FUNCTION: STARFLEETOP 0x00491770
void tPlasmaPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "plasmagauge2" );
	case 1:
		fn_004d3340( "plasmagauge3" );
	case 2:
		fn_004d3340( "plasmagauge4" );
	}
}

// FUNCTION: STARFLEETOP 0x004917a9
void tPlasmaPanel::fn_004917a9()
{
	if( field_04->vfunction64() )
	{
		char mode = field_04->vfunction66();
		if( mode == 8 )
			fn_004d3564( "A6_PLASMA", g_0084d1f4[field_0c], 3 );
		else if( mode == 10 )
			fn_004d3564( "A6_PLASMA", g_0084d1f4[field_0c], 4 );
		else
			fn_004d3564( "A6_PLASMA", g_0084d1f4[field_0c], 2 );
	}
	else
		fn_004d3564( "A6_PLASMA", g_0084d1f4[field_0c], 1 );
	if( field_04 )
	{
		switch( field_04->vfunction13() )
		{
		case 13:
			fn_004d357b( (long)"A6_PLASMA", (long)"PlasmaType", 4 );
			break;
		case 14:
			fn_004d357b( (long)"A6_PLASMA", (long)"PlasmaType", 3 );
			break;
		case 15:
			fn_004d357b( (long)"A6_PLASMA", (long)"PlasmaType", 2 );
			break;
		case 16:
		case 17:
		case 19:
		case 20:
			fn_004d357b( (long)"A6_PLASMA", (long)"PlasmaType", 1 );
			break;
		}
	}
	tBaseWeapon *weapon = dynamic_cast<tBaseWeapon *>( (tIndividualShipSystem *)field_04 );
	if( weapon )
	{
		switch( weapon->fProjectileType )
		{
		case 0:
			fn_004d3564( "A6_PLASMA", "PlasmaType", 4 );
			break;
		case 1:
			fn_004d3564( "A6_PLASMA", "PlasmaType", 3 );
			break;
		case 2:
			fn_004d3564( "A6_PLASMA", "PlasmaType", 2 );
			break;
		case 3:
		case 4:
		case 6:
		case 7:
			fn_004d3564( "A6_PLASMA", "PlasmaType", 1 );
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0049189e
void tPlasmaPanel::vfunction5( int *p )
{
	switch( *p )
	{
	case 0x100ab:
		switch( fn_004d3551( (long)"A6_PLASMA", (long)g_0084d1f4[field_0c] ) )
		{
		case 1:
		{
			field_04->vfunction63();
			static fn_0040ce21_type marker( "A6 plasma offline" );
			break;
		}
		case 2:
		{
			vfunction2( 2 );
			field_04->vfunction62();
			field_04->vfunction65( 0 );
			static fn_0040ce21_type marker( "A6 plasma online" );
			break;
		}
		case 3:
		{
			vfunction2( 2 );
			field_04->vfunction62();
			field_04->vfunction65( 8 );
			static fn_0040ce21_type marker( "A6 plasma enveloping" );
			break;
		}
		case 4:
		{
			vfunction2( 2 );
			field_04->vfunction62();
			field_04->vfunction65( 10 );
			static fn_0040ce21_type marker( "A6 plasma fake" );
			break;
		}
		}
		fn_004917a9();
		break;
	case 0x100aa:
	{
		long type = fn_004d3551( (long)"A6_PLASMA", (long)"PlasmaType" );
		tBaseWeapon *weapon = dynamic_cast<tBaseWeapon *>( (tIndividualShipSystem *)field_04 );
		if( weapon )
		{
			switch( type )
			{
			case 1:
			{
				weapon->vfunction125( 3 );
				static fn_0040ce21_type marker( "A6 plasmaF" );
				break;
			}
			case 2:
			{
				weapon->vfunction125( 2 );
				static fn_0040ce21_type marker( "A6 plasmaG" );
				break;
			}
			case 3:
			{
				weapon->vfunction125( 1 );
				static fn_0040ce21_type marker( "A6 plasmaS" );
				break;
			}
			case 4:
			{
				weapon->vfunction125( 0 );
				static fn_0040ce21_type marker( "A6 plasmaR" );
				break;
			}
			}
		}
		fn_004917a9();
		break;
	}
	case 0x100ac:
	{
		tBaseWeapon *weapon = dynamic_cast<tBaseWeapon *>( (tIndividualShipSystem *)field_04 );
		// The slot returns a pointer; the original compares it as unsigned with "> 0".
		if( weapon->vfunction139() > 0 )
			weapon->vfunction137();
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491b6e _$E10

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491b6f _$E9

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491b70 _$E8

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491b71 _$E7

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491b72 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491b73 _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491b74 _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491b75 _$E3
