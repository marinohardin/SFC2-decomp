//	tMultiFusionPanel.cpp: tMultiFusionPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: points at "A6_FUSION", the panel's name.
extern const char *g_0084d178;

#include "unsorted/tMultiFusionPanel.h"









// MATCH-ONLY: inlined at both uses in the original, which has no address for it. The radio's
// value for one weapon.
__forceinline int fn_fusionMode( tBaseWeapon *pWeapon )
{
	if ( pWeapon->vfunction64() )
	{
		char type = pWeapon->vfunction66();
		if ( type == 1 )
			return 3;
		return type == 7 ? 4 : 2;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x004940c1
void tMultiFusionPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d178;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = fn_fusionMode( pWeapon );
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other = fn_fusionMode( pWeapon );
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_FUSION", "FusionRadio", mode );
}

// FUNCTION: STARFLEETOP 0x00494175
tBaseWeapon *tMultiFusionPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 9 )
			pWeapon = 0;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x004941a7
void tMultiFusionPanel::vfunction7()
{
	fn_004d3340( "fusiongauge1" );
	fn_004d3340( "fusiongauge2" );
	fn_004d3340( "fusiongauge3" );
	fn_004d3340( "fusiongauge4" );
}

#include "unsorted/tObject_0040ce21.h"

// Defined in unsorted/fn_004D3143.cpp; reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x004941d7
void tMultiFusionPanel::vfunction5( int *p )
{
	if( *p != 0x100a3 )
		return;
	switch( fn_004d3551( (long)"A6_FUSION", (long)"FusionRadio" ) )
	{
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multi fusion offline" );
		break;
	}
	case 2:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			vfunction2( 2 );
			weapon->vfunction62();
			weapon->vfunction65( 0 );
		}
		static tObject_0040ce21 marker( "A6 multi fusion online" );
		break;
	}
	case 3:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			vfunction2( 2 );
			weapon->vfunction62();
			weapon->vfunction65( 1 );
		}
		static tObject_0040ce21 marker( "A6 multi fusion overload" );
		break;
	}
	case 4:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			vfunction2( 2 );
			weapon->vfunction62();
			weapon->vfunction65( 7 );
		}
		static tObject_0040ce21 marker( "A6 multi fusion suicide overload" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049437a _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049437b _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049437c _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049437d _$E3
