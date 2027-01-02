//	tTractorPanel.cpp: tTractorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

// First, so that tNetMsg is seen as a struct before tEntity.h's forward declaration: the key is
// part of mQueueMsg's symbol.
#include "unsorted/tNetMsg_kRotateTractor.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tEntityShip.h"	// tTractorSystem
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"

long fn_004d33a8( long arg1, long arg2 );
extern const char *g_0084d194;

#include "unsorted/tTractorPanel.h"








// HYPOTHESIS: the panel keeps the system in the base's weapon pointer.
// FUNCTION: STARFLEETOP 0x00492f2f
tTractorPanel::tTractorPanel( tTractorSystem *system )
{
	field_08 = g_0084d194;
	field_04 = (tBaseWeapon *)system;
	static fn_0040ce21_type marker( "A6 tractor" );
	int mode = system->field_138;
	fn_004d33a8( 0x100d0, 1 - mode );
	fn_004d33a8( 0x100cf, mode );
	if ( !system->vfunction64() )
	{
		fn_004d33a8( 0x100ce, 0 );
	}
	else
	{
		fn_004d33a8( 0x100ce, 1 );
	}
	fn_004d3564( "A6_TRACTOR", "mTractorPower", system->field_c4.m18 );
	fn_004d3564( "A6_TRACTOR", "mTractorRotate", system->field_14c + 1 );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049300c _$E15

// FUNCTION: STARFLEETOP 0x0049300d
void tTractorPanel::vfunction6()
{
	if ( !( (tTractorSystem *)field_04 )->vfunction64() )
	{
		fn_004d33a8( 0x100ce, 0 );
	}
	else
	{
		fn_004d33a8( 0x100ce, 1 );
	}
}

// HYPOTHESIS: the argument points at the ID of the control that was used: 0x100cb switches the
// tractor on or off, 0x100cc and 0x100cd pick its mode, 0x100d2 sets its power, and 0x100d3 to
// 0x100d5 ask for a rotation (message 0x1c).
// FUNCTION: STARFLEETOP 0x0049302f
void tTractorPanel::vfunction5( int *p )
{
	int mode = 0;
	switch ( *p )
	{
	case 0x100cb:
	{
		tTractorSystem *system = (tTractorSystem *)field_04;
		if ( !system->vfunction64() )
		{
			system->vfunction62();
			if ( system->vfunction64() == true )
				fn_004d33a8( 0x100cb, 1 );
		}
		else
		{
			system->vfunction63();
			if ( !system->vfunction64() )
				fn_004d33a8( 0x100cb, 0 );
		}
		static tObject_0040ce21 marker( "A6 tractor engage" );
		break;
	}
	case 0x100cc:
		mode = 1;
	case 0x100cd:
	{
		tTractorSystem *system = (tTractorSystem *)field_04;
		system->fn_00454803( mode );
		int now = system->field_138;
		fn_004d33a8( 0x100d0, 1 - now );
		fn_004d33a8( 0x100cf, now );
		break;
	}
	case 0x100d2:
	{
		tValue<long> *power = &( (tTractorSystem *)field_04 )->field_c4;
		power->vfunction2( fn_004d3551( (long)"A6_TRACTOR", (long)"mTractorPower" ) );
		break;
	}
	case 0x100d3:
	{
		tNetMsg_kRotateTractor msg;
		msg.field_4 = 0;
		gNetControl.mQueueMsg( &msg, 0x1c, ( (tTractorSystem *)field_04 )->vfunction37(), 0.0 );
		break;
	}
	case 0x100d4:
	{
		tNetMsg_kRotateTractor msg;
		msg.field_4 = 1;
		gNetControl.mQueueMsg( &msg, 0x1c, ( (tTractorSystem *)field_04 )->vfunction37(), 0.0 );
		break;
	}
	case 0x100d5:
	{
		tNetMsg_kRotateTractor msg;
		msg.field_4 = 2;
		gNetControl.mQueueMsg( &msg, 0x1c, ( (tTractorSystem *)field_04 )->vfunction37(), 0.0 );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004931c1 _$E17
