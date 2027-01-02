//	tMultiDisruptorPanel.cpp: tMultiDisruptorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tMultiplePanel.h"

#include "unsorted/tMultiDisruptorPanel.h"









// HYPOTHESIS: points at "A6_DISRUPTOR", the panel's name.
extern const char *g_0084d168;

// FUNCTION: STARFLEETOP 0x00493a24
void tMultiDisruptorPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d168;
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
	fn_004d3564( "A6_DISRUPTOR", "DisruptRadio", mode );
}

// FUNCTION: STARFLEETOP 0x00493abe
tBaseWeapon* tMultiDisruptorPanel::vfunction9( int param_1 )
{
	tBaseWeapon* weapon = 0;

	while ( !weapon )
	{
		weapon = tMultiplePanel::vfunction9( param_1 );

		if ( !weapon )
		{
			return 0;
		}

		// HYPOTHESIS: the type ids 3 to 6 are the disruptors.
		int type = weapon->vfunction13();

		if ( type < 3 || type > 6 )
		{
			weapon = 0;
		}
	}

	return weapon;
}

// FUNCTION: STARFLEETOP 0x00493af5
void tMultiDisruptorPanel::vfunction7()
{
	fn_004d3340( "A6_Disruptor_Gauge_2" );
	fn_004d3340( "A6_Disruptor_Gauge_3" );
	fn_004d3340( "A6_Disruptor_Gauge_4" );
}

#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00493b19
void tMultiDisruptorPanel::vfunction5( int *p )
{
	if( *p != 0x1009c )
		return;
	switch( fn_004d3551( (long)"A6_DISRUPTOR", (long)"DisruptRadio" ) )
	{
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multi disruptor offline" );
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
		static tObject_0040ce21 marker( "A6 multi disruptor online" );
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
		static tObject_0040ce21 marker( "A6 disruptor overload" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493c55 _$E5

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493c56 _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493c57 _$E3
