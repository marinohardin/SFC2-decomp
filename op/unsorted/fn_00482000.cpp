// Unit:      unsorted/fn_00482000.cpp
// Functions: 0x00482133 to 0x00482a2e, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Skirmish.h"
#include "unsorted/tShipUI.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tCampaignState.h"
#include "unsorted/tSkirmConnector.h"
#include "unsorted/tObject_0090b730.h"

long fn_004d33a8( long arg1, long arg2 );
void fn_004d34c5( int id, bool enable );
void fn_004d3564( const char* psz1, const char* psz2, int n );
extern long g_0084aba4[5];

#include "unsorted/fn_0048270f_object.h"
// The class is in the header above; empty lines keep the line numbers.
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_0052a2ae_owner.h"
#include "unsorted/fn_004832a6_owner.h"
#include "unsorted/tShip.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/c_00447bbb.h"
#include "unsorted/c_00546027.h"

C_0060e11e *fn_0060e11e();
bool fn_004d31ed( const char* name, int arg, void* p, int width, int height );
long fn_004d338b( long arg1 );
extern long g_0084abb8[5];
extern char g_0084a8a0[];
bool fn_004d31b2( long arg1, long arg2 );
void fn_004d32c4( const char* name );
void fn_004d3340( const char* name );
// The name of a state ("SelectGame").
extern const char *g_0084abcc;

// HYPOTHESIS: __stdcall (it does not read ecx); the owner is unknown.
// FUNCTION: STARFLEETOP 0x00482133
void __stdcall fn_00482133( int count )
{
	for ( int i = 0; i < 5; i++ )
	{
		bool enable = i >= count - 1;
		fn_004d34c5( 0x10066 + i, enable );
		fn_004d34c5( 0x1005c + i, enable );
		fn_004d34c5( 0x1002d + i, enable );
		fn_004d34c5( 0x1003e + i, enable );
		fn_004d34c5( 0x1004d + i, enable );
		fn_004d34c5( 0x10052 + i, enable );
	}
}

// HYPOTHESIS: sets each computer team's controls: off for a team whose own control is set and which
// the mission has a place for.
// FUNCTION: STARFLEETOP 0x004821a4
void tState_Skirmish::fn_004821a4()
{
	C_0060e11e *script = fn_0060e11e();
	for ( int i = 0; i < 5; i++ )
	{
		bool enable;
		if ( script )
		{
			int last = ( (fn_0052a2ae_owner *)script )->fn_0052a2ae() - 1;
			if ( fn_004d338b( g_0084abb8[i] ) && i < last )
				enable = false;
			else
				enable = true;
		}
		else
			enable = !fn_004d338b( g_0084abb8[i] );
		fn_004d34c5( 0x10066 + i, enable );
		fn_004d34c5( 0x1005c + i, enable );
		fn_004d34c5( 0x1002d + i, enable );
		fn_004d34c5( 0x1004d + i, enable );
		fn_004d34c5( 0x10052 + i, enable );
	}
}

// HYPOTHESIS: opens the advanced skirmish screen and gives its controls their values.
// FUNCTION: STARFLEETOP 0x0048224d
void tState_Skirmish::fn_0048224d()
{
	field_0x1120 = 1;
	( (fn_004832a6_owner *)field_0x1154 )->fn_004832a6( 1 );
	field_0x1118 = "CustomSkirmishADV";
	field_0x111c = (long)"SkirmishTeamADV";
	fn_004d31ed( field_0x1118, 1, g_0084a8a0, 640, 480 );
	fn_0048249b( field_0x11ac );
	fn_004d33a8( 0x10027, field_0x1294 );
	fn_0047ffe0();
	fn_00481c8e( field_0x1288, field_0x128c );
	( (tSkirmConnector *)field_0x1154 )->fn_004831f7();
	fn_004d33a8( 0x1006b, gObject_0092deb4->vfunction27() );
	fn_004d33a8( 0x10023, gObject_0090b730.fn_0060ca9e() );
	fn_004821a4();
	fn_004d33a8( 0x10038, gObject_0092deb4->vfunction39() );
}

// FUNCTION: STARFLEETOP 0x0048232a
void tState_Skirmish::fn_0048232a()
{
	const char *name = "CustomSkmsh";
	( (c_0045dece *)&field_0x1124 )->fn_0045dece( &name );
	fn_0048224d();
}

// HYPOTHESIS: opens the custom skirmish screen, as 0x0048224d opens the advanced one.
// FUNCTION: STARFLEETOP 0x00482351
void tState_Skirmish::fn_00482351()
{
	field_0x1120 = 0;
	( (fn_004832a6_owner *)field_0x1154 )->fn_004832a6( 1 );
	field_0x1118 = "CustomSkmsh";
	field_0x111c = (long)"SkirmTeam";
	fn_004d31ed( field_0x1118, 1, g_0084a8a0, 640, 480 );
	fn_00481c8e( field_0x1288, field_0x128c );
	fn_0048249b( field_0x11ac );
	fn_0047ffe0();
	fn_004d33a8( 0x10027, field_0x1294 );
	( (tSkirmConnector *)field_0x1154 )->fn_004831f7();
	fn_004d33a8( 0x1006b, gObject_0092deb4->vfunction27() );
	fn_004d33a8( 0x10023, gObject_0090b730.fn_0060ca9e() );
	fn_004821a4();
	fn_00482435();
	fn_004d33a8( 0x10038, gObject_0092deb4->vfunction39() );
}

// FUNCTION: STARFLEETOP 0x00482435
void tState_Skirmish::fn_00482435()
{
	for ( int i = 0; i < 5; i++ )
	{
		fn_004d33a8( 0x10057 + i, field_0x1214[i] );
		fn_004d33a8( 0x10043 + i, field_0x11d8[i] );
		fn_004d33a8( 0x10048 + i, field_0x11ec[i] );
		fn_004d33a8( 0x10061 + i, field_0x1200[i] );
		fn_004d33a8( 0x10028 + i, field_0x11b0[i] );
		fn_004d33a8( 0x10039 + i, field_0x11c4[i] );
	}
}

// FUNCTION: STARFLEETOP 0x0048249b
void tState_Skirmish::fn_0048249b( int team )
{
	field_0x11ac = team;
	( (tSkirmConnector *)field_0x1154 )->fn_00483190( team );
	fn_004d3564( field_0x1118, (const char *)field_0x111c, field_0x11ac );
	for ( int i = 0; i < 5; i++ )
		fn_004d33a8( g_0084aba4[i], field_0x11b0[i] );
}

// HYPOTHESIS: closes the open screen and goes back to the one under it on the stack of names;
// false when that is the game selection, which is not a screen of this state.
// FUNCTION: STARFLEETOP 0x004824f6
bool tState_Skirmish::fn_004824f6()
{
	fn_004d32c4( field_0x1118 );
	field_0x1118 = *( (c_0045dece *)&field_0x1124 )->mBegin();
	( (c_0045dece *)&field_0x1124 )->fn_0045df4b();
	if ( field_0x1118 == g_0084abcc )
	{
		( (fn_004832a6_owner *)field_0x1154 )->fn_004832a6( 0 );
		fn_004d31b2( (long)"MapIcons", 0 );
		fn_004d3340( "MapIcons" );
		return false;
	}
	if ( field_0x1118 == "CustomSkmsh" )
		fn_00482351();
	else if ( field_0x1118 == "CustomSkirmishADV" )
		fn_0048224d();
	else if ( field_0x1118 == "shipHull" )
		fn_004819a4();
	else if ( field_0x1118 == vfunction13() )
	{
		( (fn_004832a6_owner *)field_0x1154 )->fn_004832a6( 0 );
		fn_004d31b2( (long)"MapIcons", 0 );
		fn_004d3340( "MapIcons" );
		if ( ( (tSkirmConnector *)field_0x1154 )->fn_00483290() == 0 )
			( (tSkirmConnector *)field_0x1154 )->fn_00482f07( 0, 0, true );
		fn_00482671();
		fn_004826c4();
		fn_004d31ed( field_0x1118, 1, g_0084a8a0, 640, 480 );
		fn_00481c8e( field_0x1288, field_0x128c );
		fn_004d33a8( 0x10023, gObject_0090b730.fn_0060ca9e() );
		fn_004d33a8( 0x10038, gObject_0092deb4->vfunction39() );
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x00482671
void tState_Skirmish::fn_00482671()
{
	( (tSkirmConnector *)field_0x1154 )->fn_00482d36();
	field_0x1151 = 0;
}

// FUNCTION: STARFLEETOP 0x00482688
void tState_Skirmish::fn_00482688()
{
	if ( field_0x1151 & 2 )
		( (tSkirmConnector *)field_0x1154 )->fn_00482d9a();
	gObject_0090b730.fn_0060c97e();
	if ( field_0x128c != field_0x1290 )
		field_0x128c = field_0x1290;
	field_0x1151 = 0;
}

// FUNCTION: STARFLEETOP 0x004826c4
void tState_Skirmish::fn_004826c4()
{
	int i = 2;
	do
	{
		if ( !( (fn_00482eef_Object *)field_0x1154 )->fn_00482f23( 0, i ) )
			gObject_0092deb4->vfunction15( i );
	} while ( i-- );
	gObject_0092deb4->vfunction109();
	gObject_0092deb4->vfunction107();
}

// FUNCTION: STARFLEETOP 0x0048270f
void fn_0048270f_object::fn_0048270f( unsigned char param_1 )
{
	if ( param_1 > 0 )
	{
		do
		{
			if ( field_0c == 4 )
			{
				field_0c = 0;
				fn_004d33a8( 0x10026, 0 );
			}
			else if ( field_0c == 3 )
			{
				field_0c = 4;
				fn_004d33a8( 0x10026, 3 );
			}
			else if ( field_0c == 2 )
			{
				field_0c = 3;
				fn_004d33a8( 0x10026, 2 );
			}
			else if ( field_0c == 0 )
			{
				field_0c = 2;
				fn_004d33a8( 0x10026, 1 );
			}
			tShipUI *p = &field_14;
			// MATCH-ONLY: the callee takes four words (ret 0x10); tShipUI.h declares three.
			void ( tShipUI::*f )( int, int, int, int ) = (void ( tShipUI::* )( int, int, int, int ))&tShipUI::fn_004cd1db;
			( p->*f )( gObject_0092deb4->vfunction39(), field_0c, (int)"HULL_TEMPLATE", field_1118 );
			do
			{
				if ( fn_00481c1d( &p->m_0c[ p->m_100c ] ) )
					break;
				p->fn_004cd2f6();
			} while ( field_14.m_100c != 0 );
			if ( fn_00481c1d( &p->m_0c[ p->m_100c ] ) )
				return;
			param_1--;
		} while ( param_1 != 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004827dc
void fn_0048270f_object::fn_004827dc( unsigned char param_1 )
{
	if ( param_1 > 0 )
	{
		do
		{
			if ( field_0c == 4 )
			{
				field_0c = 3;
				fn_004d33a8( 0x10026, 2 );
			}
			else if ( field_0c == 3 )
			{
				field_0c = 2;
				fn_004d33a8( 0x10026, 1 );
			}
			else if ( field_0c == 2 )
			{
				field_0c = 0;
				fn_004d33a8( 0x10026, 0 );
			}
			else if ( field_0c == 0 )
			{
				field_0c = 4;
				fn_004d33a8( 0x10026, 3 );
			}
			tShipUI *p = &field_14;
			// MATCH-ONLY: the callee takes four words (ret 0x10); tShipUI.h declares three.
			void ( tShipUI::*f )( int, int, int, int ) = (void ( tShipUI::* )( int, int, int, int ))&tShipUI::fn_004cd1db;
			( p->*f )( gObject_0092deb4->vfunction39(), field_0c, (int)"HULL_TEMPLATE", field_1118 );
			do
			{
				if ( fn_00481c1d( &p->m_0c[ p->m_100c ] ) )
					break;
				p->fn_004cd2f6();
			} while ( field_14.m_100c != 0 );
			if ( fn_00481c1d( &p->m_0c[ p->m_100c ] ) )
				return;
			param_1--;
		} while ( param_1 != 0 );
	}
}

// MATCH-ONLY: a __stdcall view of tState_Skirmish::fn_00482963 below, which reads ecx: the caller
// here passes its own ecx on untouched, so it is probably a member of tState_Skirmish too.
c_00546027 * __stdcall fn_00482963( tObject_0042496f *entity );

// HYPOTHESIS: gives an entity the damage, the stores and the officers of its stored ship, with the
// damage state's entry 14 at least 1. __stdcall (it does not read ecx); the owner is unknown.
// MATCH-ONLY: the casts reach the classes the callees are claimed on.
// FUNCTION: STARFLEETOP 0x004828ad
void __stdcall fn_004828ad( tObject_0042496f *entity )
{
	if ( entity )
	{
		c_00546027 *ship = fn_00482963( entity );
		if ( ship )
		{
			tDamageState damage( *(tDamageState *)ship->fn_005462de() );
			if ( damage.field_0x25[14] == 0 )
				damage.field_0x25[14] = 1;
			tShipSystemMask mask;
			mask.fn_00447aa7( entity );
			( (c_00447bbb *)&mask )->fn_00447bbb( 0, (c_00447bbb_arg *)&ship->fn_005462e5(), ship->fn_005462ec() );
			mask.fn_00447b7a( entity );
		}
	}
}

#include "unsorted/tEntity.h"
#include "unsorted/fn_00419be0_owner.h"

// HYPOTHESIS: finds the ship an entity stands for: the one with the entity's database ID, in the
// team with the entity's fleet ID.
// MATCH-ONLY: the casts reach the classes the callees are claimed on.
// FUNCTION: STARFLEETOP 0x00482963
c_00546027 *tState_Skirmish::fn_00482963( tObject_0042496f *entity )
{
	int id = ( (fn_00419be0_owner *)entity )->fn_00419be0();
	if ( id )
	{
		int fleet = entity->field_0x60;
		for ( std::vector< tPlayingTeamInfo >::iterator team = field_0x119c.begin(); team != field_0x119c.end(); ++team )
		{
			if ( fleet == team->field_0x28 )
			{
				for ( std::vector< tShip >::iterator ship = team->field_0x3c.begin(); ship != team->field_0x3c.end(); ++ship )
				{
					bool found;
					{
						nDatabase::tID shipID( id );
						found = ship->GetID() == shipID;
					}
					if ( found )
						return (c_00546027 *)ship;
				}
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00482a18
// FUNCTION: STARFLEETOP 0x00482a0e
tState_Skirmish g_00914290;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_Skirmish global.
// FUNCTION: STARFLEETOP 0x00482a2e
tState_Skirmish *fn_00482a2e()
{
	return &g_00914290;
}
