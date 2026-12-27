// Unit:      unsorted/fn_00480000.cpp
// Functions: 0x004802f4 to 0x00480ba3, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>
#include "Common/Exceptions/BaseException.h"
#include "unsorted/tShip.h"
#include "unsorted/tSetupScript.h"
#include "unsorted/tState_Skirmish.h"
#include "Tiger/tstring.h"
#include "unsorted/c_004280f1.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00483376_owner.h"
#include "unsorted/fn_0058b4b8_owner.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0052a2ae_owner.h"

// Written out in unsorted/fn_00483000.cpp (0x0048333e).
template<> std::vector< tShip >::~vector();

long fn_004d338b( long arg1 );
long __fastcall fn_005c7fb3( char* param_1 );

// HYPOTHESIS: adds the ships the players chose for a team. The ship's setters are claimed on
// placeholder classes (c_00546027, c_00546296), and the ship vector's push_back on another.
// FUNCTION: STARFLEETOP 0x004802f4
void tState_Skirmish::fn_004802f4( tPlayingTeamInfo *team, int index, int *param_3 )
{
	tShip ship;
	for( int i = 0; i < 3; i++ )
	{
		if( ((fn_00482eef_Object *)field_0x1154)->fn_00482e71( index, i ) != "" && ((fn_00482eef_Object *)field_0x1154)->fn_00482f23( index, i ) )
		{
			++*param_3;
			tString name = ((fn_00482eef_Object *)field_0x1154)->fn_00482e71( index, i );
			std::string spec( name.mCharStr() );
			( (c_00546296 *)&ship )->fn_00546799( spec );
			tShipSystemMask mask = ((fn_00482eef_Object *)field_0x1154)->fn_00482f85( index, i );
			( (c_00546027 *)&ship )->fn_00546480( (int)mask.fn_00447ce4() );
			( (c_00546027 *)&ship )->fn_00546325( (int)mask.fn_00447cf2() );
			( (c_00546027 *)&ship )->fn_00546787( (int)mask.fn_00447ceb() );
			{
				nDatabase::tID id( *param_3 );
				ship.SetID( id );
			}
			( (fn_00483376_owner *)&team->field_0x3c )->fn_00483376( (int)&ship );
		}
	}
}

// HYPOTHESIS: adds the ships of a computer team, built from the setup controls, with the clock
// set to another date for the time of each build.
// FUNCTION: STARFLEETOP 0x004804c5
void tState_Skirmish::fn_004804c5( tPlayingTeamInfo *team, int index )
{
	tShip ship;
	int slot = index - 1;
	for( int i = 0; i < 3; i++ )
	{
		if( i < field_0x1200[slot] + 1 )
		{
			int low = fn_004d338b( 0x10042 + index ) + 3;
			int high = fn_004d338b( 0x10047 + index ) + 3;
			int kind = 0;
			switch( field_0x1214[slot] )
			{
			case 0:
				kind = 1;
				break;
			case 1:
				kind = 0;
				break;
			case 2:
				kind = 2;
				break;
			case 3:
				kind = 2;
				break;
			}
			if( low < 3 )
				low = 3;
			if( low > 12 )
				low = 12;
			if( high < 3 )
				high = 3;
			if( high > 12 )
				high = 12;
			tMetaSpecLoader::tCreateShipParams params( 0, 2000, low, high, kind, 0x76 );
			tCurrentTime time( fn_005c7fb3( (char*) &gObject_0090b730 ), 1, 1, 0, 0, 7, 25, 100 );
			tCurrentTime saved = field_0x12ac->fn_0058b4b8();
			field_0x12ac->fn_0058b484( time );
			field_0x12ac->fn_0058be95( ship, team->field_0x1c, params, 1 );
			field_0x12ac->fn_0058b484( saved );
			( (fn_00483376_owner *)&team->field_0x3c )->fn_00483376( (int)&ship );
		}
	}
}

// HYPOTHESIS: the object is a tSetupScript; fn_005EE000.cpp declares it with this class.
class fn_00534f60_owner;
extern fn_00534f60_owner g_00c2f468;

// HYPOTHESIS: hands each team and its ships to the setup script, the first with the player's name;
// it stops at the count 0x0052a2ae reads from the argument.
// FUNCTION: STARFLEETOP 0x00480677
void tState_Skirmish::fn_00480677( class C_0060e11e *param_1 )
{
	std::string name = "";
	bool named = false;
	int count = 0;
	for( std::vector< tPlayingTeamInfo >::iterator team = field_0x119c.begin(); team != field_0x119c.end() && ( (fn_0052a2ae_owner *)param_1 )->fn_0052a2ae() > count; count++, ++team )
	{
		int race = team->field_0x1c;
		int index = team->field_0x28;
		tString *player = (tString *)gObject_0092deb4->vfunction5();
		name = player->mCharStr();
		if( !named )
		{
			named = true;
			( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a66b( 0 );
			( (tSetupScript &)g_00c2f468 ).fn_005352d5( name, index, race );
			fn_00480abf( index, team->field_0x3c, team->field_0x54 );
		}
		switch( team->field_0x4c )
		{
		case 1:
		case 3:
			if( team->field_0x54 )
			{
				( (tSetupScript &)g_00c2f468 ).fn_005353e7( index, team->field_0x20, race );
				fn_00480abf( index, team->field_0x3c, team->field_0x54 );
			}
			break;
		}
	}
}

char fn_0040503b( const std::string& param_1, char* param_2 );

// HYPOTHESIS: six values, which tState_Multiplayer adds to its counts.
extern int g_00915724[6];

// HYPOTHESIS: hands the ships chosen for one team to the setup script and the player's object.
// FUNCTION: STARFLEETOP 0x004807e7
void tState_Skirmish::fn_004807e7( int team )
{
	std::vector< tShip > ships;
	tShip ship;
	tString player( "AI" );
	field_0x12a8 = team;
	( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a66b( 0 );
	( (tSetupScript &)g_00c2f468 ).fn_005352d5( player, 0, ((fn_00482eef_Object *)field_0x1154)->fn_00482eef( team, 0 ) );
	gObject_0092deb4->vfunction8( 0 );
	int i;
	for( i = 0; i < 3; i++ )
	{
		tShipSystemMask mask;
		gObject_0092deb4->vfunction84( &mask, i );
	}
	for( i = 0; i < 3; i++ )
	{
		tString name = ((fn_00482eef_Object *)field_0x1154)->fn_00482e71( team, i );
		std::string spec( name.mCharStr() );
		if( !fn_0040503b( spec, "" ) )
		{
			( (c_00546296 *)&ship )->fn_00546799( spec );
			( (fn_00483376_owner *)&ships )->fn_00483376( (int)&ship );
		}
	}
	i = 0;
	for( int *value = g_00915724; value < &g_00915724[6]; value++ )
	{
		gObject_0092deb4->vfunction22( *value, i );
		i++;
	}
	fn_00480abf( 0, ships, false );
	for( i = 0; i < 3; i++ )
	{
		if( ((fn_00482eef_Object *)field_0x1154)->fn_00482e71( team, i ) != "" && ((fn_00482eef_Object *)field_0x1154)->fn_00482f23( team, i ) )
		{
			tShipSystemMask mask = ((fn_00482eef_Object *)field_0x1154)->fn_00482f85( team, i );
			if( mask.fn_00508f68() )
				gObject_0092deb4->vfunction84( &mask, i );
		}
	}
}

// HYPOTHESIS: hands the name and the ID of each ship to the setup script. The symbol table calls
// this nDataStore::tStreamable::~tStreamable, from the vftable the inlined copy of the ID stores.
// MATCH-ONLY: the original reads shipID.GetObjectID(). The linker shares that body with
// tBaseException::GetFile (0x006fd600, both return the field at +0x0c), and the symbol table has
// only the second name, so the call is written with it, as in fn_005CBA1F.cpp.
// FUNCTION: STARFLEETOP 0x00480abf
void tState_Skirmish::fn_00480abf( int param_1, const std::vector< class tShip > & ships, bool param_3 )
{
	int index = 0;
	for( std::vector< tShip >::const_iterator ship = ships.begin(); ship != ships.end(); ++ship )
	{
		std::string name = ship->fn_00546296();
		nDatabase::tID shipID = ship->GetID();
		int32u id = (int32u)( (nException::tBaseException &)shipID ).tBaseException::GetFile();
		if( param_3 )
			( (tSetupScript &)g_00c2f468 ).fn_0053535f( param_1, name.c_str(), index, 0, 0, id );
		else
			( (tSetupScript &)g_00c2f468 ).fn_0053533e( name.c_str(), index, 0, 0, id );
		index++;
	}
}

#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tCampaignState.h"
#include "unsorted/tSkirmConnector.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_0048179b_Object.h"
#include "unsorted/fn_0048270f_object.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/fn_00898c24_object.h"

// Defined in unsorted/fn_00483000.cpp (0x0048340c).
template<> std::vector< tPlayingTeamInfo >::iterator std::vector< tPlayingTeamInfo >::erase( iterator first, iterator last );

C_0060e11e *fn_0060e11e();
char fn_0046a713();
char fn_0046a9f3();
bool fn_004d31b2( long arg1, long arg2 );
void fn_004d3306( long arg1 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d3416( long arg1 );
void fn_004d342e( long arg1 );
void fn_0052ea02();

// HYPOTHESIS: the controls of the computer teams, the name of the dialog that asks before the
// setup is left, and the names of the states the last two controls open.
extern long g_0084aba4[5];
extern const char *g_0084abd0;
extern const char *g_0084abd4;
extern const char *g_0084abdc;

// MATCH-ONLY: the original passes the connector's setters a byte where 0x00482ed3 is claimed with an
// int, and an int as it is where 0x00482f07 is claimed with a bool; these give the calls those types.
typedef void ( tState_Skirmish::*fn_00482ed3_method )( int, char, int );
typedef void ( tSkirmConnector::*fn_00482f07_method )( int, char, char );
#define SET_RACE ( ( (tState_Skirmish *)field_0x1154 )->*( (fn_00482ed3_method)&tState_Skirmish::fn_00482ed3 ) )
#define SET_PRESENT ( ( (tSkirmConnector *)field_0x1154 )->*( (fn_00482f07_method)&tSkirmConnector::fn_00482f07 ) )

// MATCH-ONLY: the claims at 0x004d3416 and 0x004d342e are declared void; their result, the control's
// new value, is reached through a cast.
#define STEP_CONTROL( result, id ) \
	if( !fn_0046a9f3() ) \
		result = ( (long (*)( long ))fn_004d3416 )( id ); \
	else \
		result = ( (long (*)( long ))fn_004d342e )( id )

// HYPOTHESIS: runs the setup's controls. Once the mission has started it only hands the script on;
// while the leave dialog is open only its two buttons count.
// MATCH-ONLY: in case 0x105 the team goes through the index one below it; read straight from the
// member, VC6 keeps both in one register where the original copies it with lea edi, [eax].
// FUNCTION: STARFLEETOP 0x00480ba3
void tState_Skirmish::vfunction3()
{
	c_0046aa10_message msg;

	if( field_0x12a0 )
	{
		tString *mission = field_0x1198->vfunction68();
		gObject_0092deb4->vfunction114( 0 );
		( (tSetupScript &)g_00c2f468 ).fn_00534fc1( mission->mCharStr( 0 ), true, 4 );
		gNetControl.fn_00431551();
		gNetControl.fn_0043307e( 1, 0 );
		gNetControl.fn_00433033( 1, 0 );
		field_0x12a0 = 0;
		return;
	}
	while( fn_0046aa10( &msg ) )
	{
		if( field_0x12a4 )
		{
			switch( msg.id )
			{
			case 0x10036:
				fn_004d32c4( g_0084abd0 );
				gObject_0090b730.fn_0060cac6();
				fn_00469e0c( "Upsell" );
				return;
			case 0x10037:
				field_0x12a4 = 0;
				gObject_0090b730.fn_0060cac6();
				fn_004d32c4( g_0084abd0 );
				break;
			}
			continue;
		}
		switch( msg.id )
		{
		case 0x105:
		{
			g_00c2f468.fn_00534f60();
			field_0x119c.clear();
			fn_004817ef( msg.id );
			int team = 0;
			switch( field_0x114c )
			{
			case 0:
			{
				( (tSkirmConnector *)field_0x1154 )->fn_00482e2a( team, field_0x1150, ( (fn_0048179b_Object *)&field_0x14 )->fn_0048179b() );
				( (tSkirmConnector *)field_0x1154 )->fn_00482e9f( team, field_0x1150, field_0x14.m_08 );
				SET_RACE( team, field_0x1150, field_0x14.m_04 );
				SET_PRESENT( team, field_0x1150, 1 );
				tShipSystemMask mask;
				( (tSkirmConnector *)field_0x1154 )->fn_00482f3b( team, field_0x1150, mask );
				fn_004d33a8( (char)field_0x1150 + 0x10009, 1 );
				if( field_0x1118 == "CustomSkmsh" || field_0x1118 == "CustomSkirmishADV" )
					( (tSkirmConnector *)field_0x1154 )->fn_004831f7();
				break;
			}
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			{
				int index = field_0x114c - 1;
				team = index + 1;
				( (tSkirmConnector *)field_0x1154 )->fn_00482e2a( team, field_0x1152, ( (fn_0048179b_Object *)&field_0x14 )->fn_0048179b() );
				( (tSkirmConnector *)field_0x1154 )->fn_00482e9f( team, field_0x1152, field_0x14.m_08 );
				SET_RACE( team, field_0x1152, field_0x14.m_04 );
				SET_PRESENT( team, field_0x1152, 1 );
				tShipSystemMask mask;
				( (tSkirmConnector *)field_0x1154 )->fn_00482f3b( team, field_0x1150, mask );
				( (tSkirmConnector *)field_0x1154 )->fn_00483190( team );
				if( field_0x1118 == "CustomSkmsh" || field_0x1118 == "CustomSkirmishADV" )
					( (tSkirmConnector *)field_0x1154 )->fn_004831f7();
				fn_004d33a8( (char)field_0x1150 + 0x1000c, 1 );
				break;
			}
			}
			gObject_0092deb4->vfunction38( ( (fn_00482eef_Object *)field_0x1154 )->fn_00482eef( 0, 0 ) );
			( (c_0045dece *)&field_0x1124 )->fn_0045df4b();
			( (c_0045dece *)&field_0x1124 )->fn_0045df4b();
			break;
		}
		case 0x103:
			if( fn_0060e11e() )
			{
				fn_0052ea02();
				if( ( (tSkirmConnector *)field_0x1154 )->fn_00483290() == 0 )
				{
					SET_PRESENT( 0, 0, 1 );
					field_0x1151 |= 2;
				}
				fn_004826c4();
				field_0x12a0 = 1;
				vfunction22();
				if( field_0x1151 )
				{
					fn_00482671();
					field_0x12a0 = 2;
				}
			}
			break;
		case 0x102:
			fn_004d31ed( g_0084abd0, 0, 0, 640, 480 );
			field_0x12a4 = 1;
			break;
		case 0x202:
			if( msg.m_04 == (int)field_0x1198 )
			{
				if( field_0x1198->vfunction70() == field_0x1288 )
				{
					msg.id = 0x103;
					fn_0046aa2b( &msg );
					break;
				}
				for( int i = 0; i < 5; i++ )
				{
					field_0x1200[i] = 0;
					field_0x11b0[i] = i + 1;
				}
				fn_00482671();
				fn_00481f7b( field_0x1198->vfunction70(), 0 );
				field_0x1151 |= 1;
			}
			else
				field_0x1151 |= 1;
			break;
		case 0x10009:
		case 0x1000a:
		case 0x1000b:
			field_0x1150 = msg.id - 0x10009;
			SET_PRESENT( 0, field_0x1150, fn_004d338b( msg.id ) );
			field_0x1151 |= 2;
			break;
		case 0x10006:
		case 0x10007:
		case 0x10008:
		{
			field_0x1152 = msg.id - 0x10006;
			long team = fn_004d3551( (long)field_0x1118, field_0x111c );
			field_0x114c = 1;
			if( team == -1 )
				break;
			field_0x114c = team;
			fn_004817ef( msg.id );
			break;
		}
		case 0x10003:
		case 0x10004:
		case 0x10005:
			fn_004d3306( (long)"systemicons" );
			fn_004d31b2( (long)"systemicons", 0 );
			fn_004d3340( "systemicons" );
			field_0x114c = 0;
			field_0x1150 = msg.id - 0x10003;
			fn_004817ef( msg.id );
			break;
		case 0x1000c:
		case 0x1000d:
		case 0x1000e:
		{
			field_0x1152 = msg.id - 0x1000c;
			long team = fn_004d3551( (long)field_0x1118, field_0x111c );
			SET_PRESENT( team, field_0x1152, fn_004d338b( msg.id ) );
			long present = fn_004d338b( msg.id );
			SET_PRESENT( team, field_0x1152, present );
			if( present == 0 )
				( (tSkirmConnector *)field_0x1154 )->fn_00482fd6( team, (char)field_0x1152 );
			break;
		}
		case 0x1000f:
		{
			long team = fn_004d3551( (long)field_0x1118, field_0x111c );
			if( team != -1 )
			{
				fn_0048249b( team );
				field_0x1151 |= 1;
			}
			break;
		}
		case 0x10020:
			gObject_0092deb4->vfunction107();
			field_0x1228.fn_0046b731();
			fn_004d3306( (long)"MapIcons" );
		case 0x1001c:
		case 0x1001d:
		case 0x1001e:
		case 0x1001f:
			fn_004817ef( msg.id );
			break;
		case 0x10021:
			gObject_0092deb4->vfunction107();
			fn_004817ef( msg.id );
			break;
		case 0x10018:
		{
			tShipUI *ui = &field_0x14;
			do
			{
				ui->fn_004cd2c9();
			} while( !( (fn_0048270f_object *)this )->fn_00481c1d( &ui->m_0c[ui->m_100c] ) );
			ui->fn_004cd739();
			break;
		}
		case 0x10019:
		{
			tShipUI *ui = &field_0x14;
			do
			{
				ui->fn_004cd2f6();
			} while( !( (fn_0048270f_object *)this )->fn_00481c1d( &ui->m_0c[ui->m_100c] ) );
			ui->fn_004cd739();
			break;
		}
		case 0x1001a:
			( (fn_0048270f_object *)this )->fn_004827dc( 4 );
			field_0x14.fn_004cd739();
			break;
		case 0x1001b:
			( (fn_0048270f_object *)this )->fn_0048270f( 4 );
			field_0x14.fn_004cd739();
			break;
		case 0x10022:
			gObject_0092deb4->vfunction108();
			field_0x1151 |= 2;
			fn_00482688();
		case 0x104:
			if( !fn_004824f6() )
			{
				gObject_0090b730.fn_0060cac6();
				g_00898c24->vfunction9( "Erik" );
				fn_0046a713();
				return;
			}
			break;
		case 0x10033:
			fn_00469e0c( "HotKeys" );
			break;
		case 0x10034:
			fn_00469e0c( "VesselLibrary" );
			break;
		case 0x10023:
		{
			long value;
			STEP_CONTROL( value, msg.id );
			gObject_0090b730.fn_0060ca83( value );
			break;
		}
		case 0x1006b:
		{
			long value;
			STEP_CONTROL( value, msg.id );
			gObject_0092deb4->vfunction26( value );
			break;
		}
		case 0x10024:
			field_0x10 = gObject_0092deb4->vfunction39();
			fn_004807e7( 0 );
			gObject_0092deb4->vfunction102( 0x7fff );
			field_0x129c = 1;
			fn_00469e0c( "SupplyDock" );
			break;
		case 0x10025:
		{
			field_0x10 = gObject_0092deb4->vfunction39();
			long team = fn_004d3551( (long)field_0x1118, field_0x111c );
			if( team == -1 )
				break;
			fn_004807e7( team );
			gObject_0092deb4->vfunction102( 0x7fff );
			field_0x129c = 1;
			fn_00469e0c( "SupplyDock" );
			break;
		}
		case 0x10027:
			field_0x1294 ^= 1;
			fn_004d33a8( 0x10027, field_0x1294 );
			break;
		case 0x10028:
		case 0x10029:
		case 0x1002a:
		case 0x1002b:
		case 0x1002c:
		{
			long value;
			STEP_CONTROL( value, msg.id );
			int index = msg.id - 0x10028;
			while( field_0x1298 & ( 8 << value ) )
			{
				value++;
				if( value >= 6 )
					value = 0;
				fn_004d33a8( g_0084aba4[index], value );
			}
			field_0x11b0[index] = value;
			fn_004d3564( field_0x1118, (const char *)field_0x111c, index + 1 );
			( (tSkirmConnector *)field_0x1154 )->fn_00482fb6( index + 1, value );
			( (tSkirmConnector *)field_0x1154 )->fn_00483190( index + 1 );
			break;
		}
		case 0x10038:
		{
			long race;
			STEP_CONTROL( race, msg.id );
			gObject_0092deb4->vfunction38( race );
			field_0x10 = race;
			( (tState_Skirmish *)field_0x1154 )->fn_00482ed3( 0, 0, race );
			( (tSkirmConnector *)field_0x1154 )->fn_0048301f( 0, race );
			fn_00481c8e( 0, field_0x128c );
			fn_004821a4();
			g_00898c24->vfunction10( field_0x10 );
			break;
		}
		case 0x10039:
		case 0x1003a:
		case 0x1003b:
		case 0x1003c:
		case 0x1003d:
		{
			long value;
			STEP_CONTROL( value, msg.id );
			int index = msg.id - 0x10039;
			field_0x11c4[index] = value;
			for( int i = 0; i < 3; i++ )
				( (tState_Skirmish *)field_0x1154 )->fn_00482ed3( index + 1, i, value - 1 );
			( (tSkirmConnector *)field_0x1154 )->fn_0048301f( index + 1, value - 1 );
			fn_004d3564( field_0x1118, (const char *)field_0x111c, index + 1 );
			fn_004821a4();
			break;
		}
		case 0x10043:
		case 0x10044:
		case 0x10045:
		case 0x10046:
		case 0x10047:
		{
			long value;
			STEP_CONTROL( value, msg.id );
			int index = msg.id - 0x10043;
			field_0x11d8[index] = value;
			if( fn_004d338b( index + 0x10048 ) < value )
			{
				fn_004d33a8( index + 0x10048, value );
				field_0x11ec[index] = value;
			}
			break;
		}
		case 0x10048:
		case 0x10049:
		case 0x1004a:
		case 0x1004b:
		case 0x1004c:
		{
			long value;
			STEP_CONTROL( value, msg.id );
			int index = msg.id - 0x10048;
			field_0x11ec[index] = value;
			if( fn_004d338b( index + 0x10043 ) > value )
			{
				fn_004d33a8( index + 0x10043, value );
				field_0x11d8[index] = value;
			}
			break;
		}
		case 0x10057:
		case 0x10058:
		case 0x10059:
		case 0x1005a:
		case 0x1005b:
		{
			long value;
			STEP_CONTROL( value, msg.id );
			field_0x1214[msg.id - 0x10057] = value;
			break;
		}
		case 0x10061:
		case 0x10062:
		case 0x10063:
		case 0x10064:
		case 0x10065:
		{
			long value;
			STEP_CONTROL( value, msg.id );
			field_0x1200[msg.id - 0x10061] = value;
			break;
		}
		case 0x10032:
			fn_00469e0c( g_0084abd4 );
			return;
		case 0x10035:
			gObject_0092deb4->vfunction6( 0 );
			fn_00469e0c( g_0084abdc );
			return;
		}
	}
}

#undef SET_RACE
#undef SET_PRESENT
#undef STEP_CONTROL
