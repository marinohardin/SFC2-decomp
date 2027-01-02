//	tMultiPlasmaXPanel.cpp: tMultiPlasmaXPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_0040ce21_type.h"

// HYPOTHESIS: points at "A6_PLASMAX", the panel's name.
extern const char *g_0084d1b8;

#include "unsorted/tMultiPlasmaXPanel.h"









// FUNCTION: STARFLEETOP 0x00495181
void tMultiPlasmaXPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1b8;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = pWeapon->vfunction64() ? 2 : 1;
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other = pWeapon->vfunction64() ? 2 : 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PLASMAX", "PlasmaXRadio", mode );
	static fn_0040ce21_type marker( "A6 multi plasmaX" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495219 _$E3

// FUNCTION: STARFLEETOP 0x0049521a
tBaseWeapon *tMultiPlasmaXPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	int tries = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 0x13 )
			pWeapon = 0;
		if ( ++tries > 100 )
			break;
	}
	return pWeapon;
}

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00495256
void tMultiPlasmaXPanel::vfunction5( int *p )
{
	if( *p != 0x100b3 )
		return;
	switch( fn_004d3551( (long)"A6_PLASMAX", (long)"PlasmaXRadio" ) - 1 )
	{
	case 0:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static fn_0040ce21_type marker( "A6 multi plasmaX offline" );
		break;
	}
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction62();
			vfunction2( 1 );
		}
		static fn_0040ce21_type marker( "A6 multi plasmaX online" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495322 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495323 _$E5

// FUNCTION: STARFLEETOP 0x00495324
void tMultiPlasmaXPanel::vfunction7()
{
	fn_004d3340( "A6_PlasmaX_Gauge_2" );
	fn_004d3340( "A6_PlasmaX_Gauge_3" );
	fn_004d3340( "A6_PlasmaX_Gauge_4" );
}
