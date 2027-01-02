// Unit:      unsorted/tMultiHeavyDisruptorPanel.cpp
// Functions: 0x00494bc4 to 0x00494cb4, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiHeavyDisruptorPanel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: points at "A6_DISRUPTORH", the panel's name.
extern const char *g_0084d1a8;

// FUNCTION: STARFLEETOP 0x00494bc4
void tMultiHeavyDisruptorPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1a8;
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
	fn_004d3564( "A6_DISRUPTORH", "DisruptHRadio", mode );
}

// FUNCTION: STARFLEETOP 0x00494c5e
tBaseWeapon *tMultiHeavyDisruptorPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	while ( !pWeapon )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( !pWeapon )
			return 0;
		if ( pWeapon->vfunction13() != 8 )
			pWeapon = 0;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x00494c90
void tMultiHeavyDisruptorPanel::vfunction7()
{
	fn_004d3340( "A6_DisruptorH_Gauge_2" );
	fn_004d3340( "A6_DisruptorH_Gauge_3" );
	fn_004d3340( "A6_DisruptorH_Gauge_4" );
}

#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00494cb4
void tMultiHeavyDisruptorPanel::vfunction5( int *p )
{
	if( *p != 0x100af )
		return;
	switch( fn_004d3551( (long)"A6_DISRUPTORH", (long)"DisruptHRadio" ) )
	{
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multi disruptorH offline" );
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
		static tObject_0040ce21 marker( "A6 multi disruptorH online" );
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
		static tObject_0040ce21 marker( "A6 disruptorH overload" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00494df0 _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00494df1 _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00494df2 _$E3
