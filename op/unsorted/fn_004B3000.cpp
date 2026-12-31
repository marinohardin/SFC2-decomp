#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/fn_00456213_owner.h"
#include "unsorted/fn_004b2f8b_SubState.h"
#include "unsorted/fn_004b2fe6_Binding.h"
#include "unsorted/Object_004c5b85.h"
#include "unsorted/g_00852da8_Entry.h"
#include "Tiger/tinifile.h"

extern tEntityMgr g_008e1060;
extern char g_00c38458;		// "ASCIICharacterSet"
extern double g_00c7c148;	// the current time
extern double g_00919b48;	// HYPOTHESIS: when the transporter cursor is next chosen

int fn_004c5f52(unsigned char *text);
int fn_004c5fdb(unsigned char *text);

// Makes the table of key bindings: the fixed ones, the player's own from the bindings file, and
// then the keys that go with a modifier.
// FUNCTION: STARFLEETOP 0x004b3055
void fn_004b3055()
{
	if ( !g_00919b44 )
	{
		g_00919b44 = (fn_004c5b95_Object *)new Object_004c5b85;
	}

	( (Object_004c5b85 *)g_00919b44 )->fn_004c5be8( 0x103, 0x10005, 2, 0, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5be8( 0x102, 0x10004, 2, 0, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5be8( 0x102, 0x10006, 1, 0, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x102, 0x10006, 1, 0, 0 );

	tINIFile *file = tINIFile::mNewINIFile( "assets/specs/bindings.ini", 0 );
	if ( file )
	{
		tINISection *section = file->mGetSection( "Bindings", 0 );
		if ( section )
		{
			fn_004b2fe6_Binding *entry = g_008524d8;
			while ( 1 )
			{
				if ( entry->id < 0 )
					break;
				char text[128];
				section->mGetString( entry->key, "1", text, 127 );
				int key = !g_00c38458 ? fn_004c5f52( (unsigned char *)text ) : fn_004c5fdb( (unsigned char *)text );
				if ( key >= 0 )
					( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( key, entry->id, 0, 0, 0 );
				entry++;
			}
		}
		file->mRelease();
	}

	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '1', 0x100e8, 2, 0, 1 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '2', 0x100e8, 2, 0, 2 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '3', 0x100e8, 2, 0, 3 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '4', 0x100e8, 2, 0, 4 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '5', 0x100ed, 2, 0, 5 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '6', 0x100ee, 2, 0, 6 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '7', 0x100ef, 2, 0, 7 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '8', 0x100f0, 2, 0, 8 );

	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '1', 0x100e7, 1, 0, 1 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '2', 0x100e7, 1, 0, 2 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '3', 0x100e7, 1, 0, 3 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '4', 0x100e7, 1, 0, 4 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '5', 0x100e9, 1, 0, 5 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '6', 0x100ea, 1, 0, 6 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '7', 0x100eb, 1, 0, 7 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( '8', 0x100ec, 1, 0, 8 );

	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x10f, 0x10030, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x110, 0x10030, 2, 2, 1 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x111, 0x10030, 2, 2, 2 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x112, 0x10030, 2, 2, 3 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x113, 0x10030, 2, 2, 4 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x114, 0x100f1, 2, 2, 6 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x115, 0x100f2, 2, 2, 7 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x116, 0x100f3, 2, 2, 8 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x117, 0x10154, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x118, 0x10155, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x119, 0x10156, 2, 2, 0 );

	( (Object_004c5b85 *)g_00919b44 )->fn_004c5ebf( 0x108, 0x10009, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5ebf( 0x107, 0x1000a, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5ebf( 0x106, 0x1000b, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5ebf( 0x105, 0x1000c, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5ebf( '-', 0x10007, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5ebf( '=', 0x10008, 2, 2, 0 );

	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x10f, 0x10157, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x110, 0x10158, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x111, 0x10159, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x112, 0x1015a, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x113, 0x1015b, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x114, 0x1015c, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x115, 0x1015d, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x116, 0x1015e, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x117, 0x1015f, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x118, 0x10160, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x119, 0x10161, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x11f, 0x10162, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x10d, 0x10163, 2, 2, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x11f, 0x10164, 2, 1, 0 );
	( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( 0x103, 0x10002, 0, 0, 0 );
}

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

// HYPOTHESIS: a global tMatrix at 0x00919b68; its name is not known.
// FUNCTION: STARFLEETOP 0x004b390a
// FUNCTION: STARFLEETOP 0x004b391b
tMatrix g_00919b68;

extern const char *g_00852d98;	// the template of area 3's controls
extern const char *g_00852da0;	// the template of area 6's controls

// The controls of the panels of areas 3 and 6, each with the controls made under it. The rows from
// "A3_WEAPONS" on have no template: 0x004b4482 makes those itself, and 0x004b422c unmakes all.
// HYPOTHESIS: the first row's name is not known and stands as 0 here. It is not null in the
// original; it is static data that this initializer does not store, so the match does not check it.
// The rows stand in a macro because the manifest tool reads a claimed global from one line.
#define G_00852DA8_ROWS \
{ \
	{ 0, g_00852d98, 0, 0, 0 }, \
	{ "A3_HELM", g_00852d98, 0, 0, 0 }, \
	{ "A3_SCIENCE", g_00852d98, 0, 0, 0 }, \
	{ "A3_COMM", g_00852d98, 0, 0, 0 }, \
	{ "A3_COMM_CHOICE1", g_00852d98, 0, 0, 0 }, \
	{ "A3_COMM_CHOICE2", g_00852d98, 0, 0, 0 }, \
	{ "CommButtons", g_00852d98, 0, 0, 0 }, \
	{ "A3_ENERGY", g_00852d98, 0, 0, 0 }, \
	{ "A3_2DMAP", g_00852d98, 0, 0, 0 }, \
	{ "A3_ShuttleConversion", g_00852d98, 0, 0, 0 }, \
	{ "A3_PREFS", g_00852d98, "CameraRadio", 0, 0 }, \
	{ "A6_DRONES", g_00852da0, 0, 0, 0 }, \
	{ "A6_FIGHTER", g_00852da0, "FighterRadio", 0, 0 }, \
	{ "A6_FUSION", g_00852da0, "FusionRadio", 0, 0 }, \
	{ "A6_HELLBORE", g_00852da0, "HellboreRadio", 0, 0 }, \
	{ "A6_PHOTON", g_00852da0, "PhotonRadio", 0, 0 }, \
	{ "A6_PLASMA", g_00852da0, "PlasmaRadio", "PlasmaType", "PlasmaIRadio" }, \
	{ "A6_TRACTOR", g_00852da0, "mTractorPower", "mTractorRotate", 0 }, \
	{ "A6_MULTIPLE", g_00852da0, "MultiRadio", 0, 0 }, \
	{ "A6_PHASER", g_00852da0, "PhaserRadio", 0, 0 }, \
	{ "A6_DISRUPTOR", g_00852da0, "DisruptRadio", 0, 0 }, \
	{ "A6_ESG", g_00852da0, "ESGRadius", 0, 0 }, \
	{ "A6_PPD", g_00852da0, "PPDRadio", 0, 0 }, \
	{ "A6_PHASERX", g_00852da0, "PhaserXRadio", 0, 0 }, \
	{ "A6_AMD", g_00852da0, "AMDRadio", 0, 0 }, \
	{ "A6_PHASERA", g_00852da0, "PhaserARadio", 0, 0 }, \
	{ "A6_PHASERB", g_00852da0, "PhaserBRadio", 0, 0 }, \
	{ "A6_DISRUPTORH", g_00852da0, "DisruptHRadio", 0, 0 }, \
	{ "A6_PHOTONH", g_00852da0, "PhotonHRadio", 0, 0 }, \
	{ "A6_ESGLANCE", g_00852da0, "ESGLanceRadio", 0, 0 }, \
	{ "A6_PLASMAE", g_00852da0, "PlasmaERadio", 0, 0 }, \
	{ "A6_PLASMAX", g_00852da0, "PlasmaXRadio", 0, 0 }, \
	{ "A6_MAULER", g_00852da0, "MaulerRadio", 0, 0 }, \
	{ "A6_SENSOR", g_00852da0, "ECMRadio", "ECCMRadio", 0 }, \
	{ "A3_WEAPONS", 0, 0, 0, 0 }, \
	{ "A3_ALLWEAPONS", 0, 0, 0, 0 }, \
	{ "A3_SECURITY", 0, 0, 0, 0 }, \
	{ "A3_MultiSECURITY", 0, 0, 0, 0 }, \
	{ "A3_SECURITY_CAPTURE", 0, 0, 0, 0 }, \
	{ "A6_SHUTTLE", 0, 0, 0, 0 }, \
	{ "A6_TRANSPORTER", 0, 0, 0, 0 }, \
	{ "A6_SHIELDS", 0, 0, 0, 0 }, \
	{ "A3_FLEET", 0, 0, 0, 0 }, \
	{ "A3_ENGINEER", 0, 0, 0, 0 }, \
	{ "A3_DEFENSE", 0, 0, 0, 0 }, \
}
// FUNCTION: STARFLEETOP 0x004b3932
g_00852da8_Entry g_00852da8[45] = G_00852DA8_ROWS;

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
