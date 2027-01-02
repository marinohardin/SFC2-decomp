//	tGameSpeedBar.cpp: members of tGameSpeedBar.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tGameSpeedBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35ac
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#include "Source/network/NetMsgClass.h"

#include "unsorted/tNetMsg_kSetGameSpeed.h"
// The class is in unsorted/tNetMsg_kSetGameSpeed.h; empty lines keep the line numbers.







// HYPOTHESIS: the tMinMaxFloat global at 0x009250a0 that the destructor also releases.
#include "unsorted/g_009250a0_Owner.h"
// HYPOTHESIS: an int global, read as the game speed setting (tGameState shows it as a count).
extern int g_0090bf08;

// FUNCTION: STARFLEETOP 0x004c025f
void tGameSpeedBar::vfunction49()
{
	// The speed is a whole number, at least 1.
	field_114 = (long)( field_114 + 0.5 );
	if ( field_114 < 1.0f )
		field_114 = 1.0f;
	tDragBar::vfunction49();
	tValue< long > *speed = &field_124;
	speed->vfunction2( (long)field_114 );
}

// FUNCTION: STARFLEETOP 0x004c02c1
void tGameSpeedBar::vfunction37( tAsset *asset )
{
	fn_004bfde4( asset, 0 );
	field_11c = 11.0f;
	field_118 = 1.0f;
	g_009250a0_Owner::g_009250a0.vfunction3( (float)g_0090bf08 );
	static tObject_0040ce21 marker( "Rush Hour" );
	tValue< long > *speed = &field_124;
	fn_004d35ac( speed, "GameSpeed" );
	vfunction55( g_009250a0_Owner::g_009250a0 );
	speed->vfunction2( (long)(float)g_009250a0_Owner::g_009250a0 );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004c035f _$E4

// FUNCTION: STARFLEETOP 0x004c0360
void tGameSpeedBar::vfunction55( float value )
{
	float old = field_114;
	vfunction51( value );
	if ( field_114 != old && field_0x4 != 0 )
	{
		// HYPOTHESIS: 5 and 2 are states in which the speed is not sent.
		int state = gObject_0090b730.fn_0060ca4f();
		if ( gNetControl.fn_004317bd() && state != 5 && state != 2 )
		{
			tNetMsg_kSetGameSpeed msg;
			msg.fSpeed = field_114;
			gNetControl.mQueueMsg( &msg, 0x1f, -1, 0.0 );
			tValue< long > *speed = &field_124;
			speed->vfunction2( (long)field_114 );
		}
	}
}
