//	tMultiHellborePanel.cpp: tMultiHellborePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: points at "A6_HELLBORE", the panel's name.
extern const char *g_0084d17c;

#include "unsorted/tMultiHellborePanel.h"









// FUNCTION: STARFLEETOP 0x0049437e
void tMultiHellborePanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d17c;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
	{
		if ( pWeapon->vfunction64() )
			mode = pWeapon->vfunction66() == 1 ? 3 : 2;
		else
			mode = 1;
	}
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other;
		if ( pWeapon->vfunction64() )
			other = pWeapon->vfunction66() == 1 ? 3 : 2;
		else
			other = 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_HELLBORE", "HellboreRadio", mode );
	static tObject_0040ce21 marker( "A6 multi hellbore" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00494442 _$E3

// FUNCTION: STARFLEETOP 0x00494443
tBaseWeapon *tMultiHellborePanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 0xb )
			pWeapon = 0;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x00494475
void tMultiHellborePanel::vfunction7()
{
	fn_004d3340( "hellgauge1" );
	fn_004d3340( "hellgauge2" );
	fn_004d3340( "hellgauge3" );
	fn_004d3340( "hellgauge4" );
}

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x004944a5
void tMultiHellborePanel::vfunction5( int *p )
{
	if( *p != 0x100a4 )
		return;
	switch( fn_004d3551( (long)"A6_HELLBORE", (long)"HellboreRadio" ) )
	{
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multi hellbore offline" );
		break;
	}
	case 2:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction62();
			vfunction2( 2 );
			weapon->vfunction65( 0 );
		}
		static tObject_0040ce21 marker( "A6 multi hellbore online" );
		break;
	}
	case 3:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction62();
			vfunction2( 2 );
			weapon->vfunction65( 1 );
		}
		static tObject_0040ce21 marker( "A6 multi hellbore overload" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004945e1 _$E7

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004945e2 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004945e3 _$E5
