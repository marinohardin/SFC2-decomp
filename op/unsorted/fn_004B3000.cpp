#include "unsorted/tState_Tactical.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/fn_00456213_owner.h"
#include "unsorted/fn_004b2f8b_SubState.h"

extern tEntityMgr g_008e1060;
extern double g_00c7c148;	// the current time
extern double g_00919b48;	// HYPOTHESIS: when the transporter cursor is next chosen

// HYPOTHESIS: an input event record: a kind at +0x00, flags at +0x14 and two longs at +0x18
// and +0x1c; the kind is rewritten in place. 0x004bc55a takes the two longs and fills a
// 12-byte buffer on the caller's stack.

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004b35db
void tState_Tactical::fn_004b35db( long *event )
{
	switch ( event[0] )
	{
	case 2:
		if ( event[5] & 1 )
			event[0] = 0x10025;
		else
			event[0] = ( event[5] & 2 ) ? 0x10024 : 0x10023;
		break;
	case 6:
		event[0] = 0x10027;
		if ( event[5] & 1 )
		{
			char buffer[12];
			fn_004bc55a( event[6], event[7], buffer );
		}
		break;
	}
}

// HYPOTHESIS: the player picks a point for a transporter bomb: the cursor says whether the
// transporters reach it, and a click ends the picking unless more than one bomb is left.
// The repeated statements in the arms of the flag test decide which registers hold the event and
// the entity manager; the compiler merges them.
// FUNCTION: STARFLEETOP 0x004b362e
void tState_Tactical::fn_004b362e( long *event )
{
	double now = g_00c7c148;
	if ( g_00919b48 < now )
	{
		g_00919b48 = now + 50000.0;
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
		if ( !ship )
			return;
		tPoint3 point;
		if ( !fn_004bc55a( event[6], event[7], (char *)&point ) )
			g_00898c24->vfunction9( "transOK" );
		else
		{
			float distance = g_008e1060.mGetDistanceFromEntityToPoint( (tEntity *)ship, point );
			fn_00456213_owner *transporter = (fn_00456213_owner *)( (tShipSystems *)ship->field_0xad4 )->vfunction88();
			if ( distance <= 50.0 && transporter && transporter->fn_00456213() )
				g_00898c24->vfunction9( "transOK" );
			else
				g_00898c24->vfunction9( "transNA" );
		}
	}

	switch ( event[0] )
	{
	case 2:
		if ( !( event[5] & 2 ) )
		{
			event[0] = 0x10029;
			field_470 = 0;
			g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
		}
		else
		{
			event[0] = 0x10029;
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
			if ( !ship )
				break;
			// HYPOTHESIS: an int count at +0xf0 of the system, as in tAITBombOfficer.cpp.
			char *system = (char *)( (tShipSystems *)ship->field_0xad4 )->vfunction79();
			if ( !system || *(int *)( system + 0xf0 ) > 1 )
				break;
			field_470 = 0;
			g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
		}
		break;
	case 6:
		field_470 = 0;
		g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004b3758
void tState_Tactical::fn_004b3758( long *event )
{
	switch ( event[0] )
	{
	case 2:
		event[0] = 0x10028;
		field_470 = 0;
		g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004b3793
void tState_Tactical::fn_004b3793( long *event )
{
	switch ( event[0] )
	{
	case 2:
		event[0] = 0x1002a;
		field_470 = 0;
		g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004b37ce
void tState_Tactical::fn_004b37ce( long *event )
{
	switch ( event[0] )
	{
	case 2:
		event[0] = 0x1002b;
		field_470 = 0;
		g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
		break;
	}
}

// Passes an input event on: to the sub-state first, then to the handler of the picking mode in
// field_470 while the event is inside the view; a click outside it ends the picking.
// FUNCTION: STARFLEETOP 0x004b3809
void tState_Tactical::vfunction17( int *param_1 )
{
	if ( field_48c && field_478.vfunction3()
		&& !( (fn_004b2f8b_SubState *)field_478.vfunction3() )->vfunction8( (long *)param_1 ) )
	{
		if ( !( (fn_004b7f9e_Rect *)field_1f0 )->Contains( param_1[6], param_1[7] ) )
		{
			if ( param_1[0] == 2 && field_470 )
			{
				field_470 = 0;
				g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
			}
		}
		else
		{
			switch ( field_470 )
			{
			case 4:
				fn_004b37ce( (long *)param_1 );
				break;
			case 3:
				fn_004b3793( (long *)param_1 );
				break;
			case 2:
				fn_004b3758( (long *)param_1 );
				break;
			case 1:
				fn_004b362e( (long *)param_1 );
				break;
			case 0:
				fn_004b35db( (long *)param_1 );
				break;
			default:
				fn_004b35db( (long *)param_1 );
				break;
			}
		}
	}
}

}	// namespace tState_Namespace_Tactical

// HYPOTHESIS: the argument is the screen width; at 640 or less the 800-wide panels are hidden.
// FUNCTION: STARFLEETOP 0x004b3f79
void fn_004b3f79( int width )
{
	bool show = width <= 640;
	fn_004b4018( "ShipSpeed800", show );
	fn_004b4018( "ShipSystems800", show );
	fn_004b4018( "ShipHealth800", show );
	fn_004b4018( "PhaserCapacitor800", show );
	fn_004b4018( "TargetHealth800", show );
	fn_004b4018( "Alert800", show );
	fn_004b4018( "Timers800", show );
	fn_004b4018( "A5_WEAPONS800", show );
	fn_004b4018( "A7_WEAPONS800", show );
	fn_004b4018( "A7_EMPTY800", show );
	fn_004a634c( "A5_WEAPONS800" );
	fn_004a6670( "A7_WEAPONS800", "A7_EMPTY800" );
}
