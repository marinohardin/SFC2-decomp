// tState_Multiplayer: a game state of the multiplayer screens.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tState_Multiplayer.h"

using namespace tState_Namespace_Multiplayer;

// FUNCTION: STARFLEETOP 0x0046ed64
char *tState_Multiplayer::vfunction13()
{
	return "multiplayer";
}

#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#define TOBJECT_0092DEB4_VFUNCTION30_110_ONE_ARGUMENT	// MATCH-ONLY: 0x0046f292 passes one to each
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tApplication.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_004321ef_owner.h"
#include "unsorted/fn_0047da06_slots.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/fn_00898c24_object.h"
#include "unsorted/tNetMsg_kSetPlayerRace.h"

#include "unsorted/fn_0042d5ff_owner.h"
#include "unsorted/fn_00432316_owner.h"





extern fn_0042d5ff_owner g_008f5340;
// HYPOTHESIS: the list of ship types; the getter called on it is one the linker folded with others.
extern fn_005e89fd_layout g_008949a0;
// HYPOTHESIS: the table of controls handed to 0x004d31ed with the screen's name.
extern char g_00848100[];
// HYPOTHESIS: six control numbers, the value of each chat colour, and six counts.
extern long g_008484b8[6];
extern int g_00847e5c[];
extern int g_00915724[6];

bool fn_004d31b2( long arg1, long arg2 );
bool fn_004d31ed( const char *arg1, int arg2, void *arg3, int arg4, int arg5 );
void fn_004d3306( long arg1 );
void fn_004d3340( const char *arg1 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004be461();
void fn_004311f6();
void fn_0046f160();

// MATCH-ONLY: 0x0046f160 and 0x004311f6 ignore the object the original loads into ecx for them, and
// are claimed as plain functions; these make a member of each, so that the call loads it.
typedef void ( tState_Multiplayer::*fn_0046ed6a_state_method )();
typedef void ( tNetControl::*fn_0046ed6a_net_method )();
inline fn_0046ed6a_state_method fn_0046ed6a_state( void ( *function )() )
{
	union
	{
		void ( *function )();
		fn_0046ed6a_state_method member;
	} cast;
	cast.function = function;
	return cast.member;
}
inline fn_0046ed6a_net_method fn_0046ed6a_net( void ( *function )() )
{
	union
	{
		void ( *function )();
		fn_0046ed6a_net_method member;
	} cast;
	cast.function = function;
	return cast.member;
}

// FUNCTION: STARFLEETOP 0x0046ed6a
bool tState_Multiplayer::vfunction2()
{
	gObject_0090b730.fn_0060ca42( 2 );
	gObject_0092deb4->vfunction114( 1 );
	( (fn_004321ef_owner *)&gNetControl )->fn_004321ef( 0 );
	( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a66b( 0 );

	static tObject_0040ce21 marker( "who wants play" );

	field_12 = 0;
	char *session = gNetControl.fn_00432cea();
	if ( session )
		field_2208 = *(short *)( session + 0xdc );

	if ( field_21fc )
	{
		fn_004718a2();
		fn_004d31ed( (const char *)field_0c, 0, g_00848100, 640, 480 );
		field_21cc = -1;
		fn_004d3306( (long)"systemicons" );
		fn_004d31b2( (long)"systemicons", 0 );
		fn_004d3340( "systemicons" );
		field_e64.m_1100 = 1;
		field_11 = gNetControl.fn_004317c3();
		fn_00472161();
		fn_004716c1();
		fn_00471e9f();
		fn_004d33a8( 0x1003d, field_220c );
		int player;
		if ( field_220c == 0 )
			player = *(int *)&field_1f78[ 8 ];
		else
			player = *(int *)&field_1f78[ 0xc ];
		if ( player != *(int *)&field_1f78[ 8 ] )
			gObject_0092deb4->vfunction111( ( (int *)&field_14[ 0xc ] )[ player ] );
		fn_00472ce4( (tState_Multiplayer *)player );
		for ( unsigned int k = 0; k < 6; k++ )
			( (int (*)[ 6 ])field_d94 )[ player ][ k ] += g_00915724[ k ];
		fn_00472b2b( player );
		int i;
		for ( i = 0; i < 6; i++ )
			fn_004d33a8( i + 0x10014, 0 );
		for ( i = 0; i < 6; i++ )
			fn_004d33a8( g_008484b8[ i ], fn_0046f24b( i ) );
		( this->*fn_0046ed6a_state( fn_0046f160 ) )();
		field_21fc = 0;
		fn_004d33a8( 0x10026, gObject_0092deb4->vfunction67() );
	}
	else
	{
		g_00c2f468.fn_00534f60();
		field_21d4 = "";
		field_21d0 = 0;
		fn_004718a2();
		field_0c = (int)vfunction13();
		fn_004d31ed( (const char *)field_0c, 0, g_00848100, 640, 480 );
		fn_004d31b2( (long)"systemicons", 0 );
		fn_004d3340( "systemicons" );
		field_e64.m_1100 = 1;
		field_11 = gNetControl.fn_004317c3();
		fn_00472161();
		fn_00471be3();
		field_10 = (unsigned char)fn_004d33a8( 0x10021, 0 );
		fn_004be461();
		( gNetControl.*fn_0046ed6a_net( fn_004311f6 ) )();
		*(int *)&field_1f78[ 0x14 ] = -1;
		field_1f78[ 0 ] = 1;
		*(int *)&field_1f78[ 0x10 ] = 0;
		*(int *)&field_1f78[ 0xc ] = 0;
		*(double *)&field_1f78[ 0x18 ] = 0.0;
		field_1f98 = 0.0;
		field_1fa0[ 0 ] = 1;
		int color = g_p008cc580->vfunction5( "UI", "ChatColor", 0 );
		gObject_0092deb4->vfunction66( g_00847e5c[ color ] );
		fn_004d33a8( 0x10026, color );
		tNetMsg_kSetPlayerRace msg;
		msg.field_0x4 = gNetControl.fn_00431c79();
		msg.field_0x8 = field_21d0;
		msg.field_0xc = g_008949a0.fn_005e8f25();
		msg.field_0x10 = gObject_0096ed60.fn_0052c39f();
		msg.field_0x14 = g_008f5340.fn_0042d5ff();
		( (int *)&field_14[ 0x38 ] )[ msg.field_0x4 ] = msg.field_0xc;
		( (int *)&field_14[ 0x50 ] )[ msg.field_0x4 ] = msg.field_0x10;
		( (int *)&field_14[ 0x68 ] )[ msg.field_0x4 ] = msg.field_0x14;
		gNetControl.mQueueMsg( &msg, 0x34, -1, -1.0 );
		fn_00470e13();
		reinterpret_cast<fn_0047da06_slots *>( gObject_0092deb4 )->vfunction38( 0 );
		g_00898c24->vfunction9( "starrow" );
		for ( int i = 0; i < 6; i++ )
			fn_004d33a8( i + 0x10014, 0 );
		( this->*fn_0046ed6a_state( fn_0046f160 ) )();
		gNetControl.fn_00433f3e();
	}
	return true;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0046f15f _$E27

// HYPOTHESIS: declared here until fn_004D3143.h (outside this lane) declares it.
void fn_004d3455( long arg1 );

// FUNCTION: STARFLEETOP 0x0046f160
void fn_0046f160()
{
	int local = gNetControl.fn_00431c79();
	int i = 0;
	do
	{
		if ( i != local - 1 )
		{
			fn_004d3455( i + 0x10064 );
			fn_004d3455( i + 0x1006a );
		}
		i++;
	} while ( i < 6 );
}

class tObject;
void fn_004d32c4( const char *arg1 );
void fn_00471a9a();

// HYPOTHESIS: field_1f68 holds the names of the screens to leave, read as the library's vector of
// pointers, whose erase is 0x00603dee.
inline std::vector< void * > &fn_0046f197_names( fn_005717f7_vector &v )
{
	return *(std::vector< void * > *)&v;
}

// FUNCTION: STARFLEETOP 0x0046f197
bool tState_Multiplayer::vfunction4()
{
	gObject_0092deb4->vfunction114( 1 );
	if ( field_21fc )
	{
		fn_004d32c4( (const char *)field_0c );
		return true;
	}
	( this->*fn_0046ed6a_state( fn_00471a9a ) )();
	fn_004d3306( (long)"systemicons" );
	fn_004d32c4( (const char *)field_0c );
	while ( fn_0046f197_names( field_1f68 ).size() )
	{
		fn_004d32c4( (const char *)fn_0046f197_names( field_1f68 ).back() );
		fn_0046f197_names( field_1f68 ).pop_back();
	}
	// MATCH-ONLY: the range erase (0x00425ed6), kept as a vector of tObject pointers'.
	( (std::vector< tObject * > *)&field_1f68 )->erase( (tObject **)fn_0046f197_names( field_1f68 ).begin(), (tObject **)fn_0046f197_names( field_1f68 ).end() );
	( gNetControl.*fn_0046ed6a_net( fn_004311f6 ) )();
	gObject_0092deb4->vfunction38( field_21d0 );
	return true;
}

// FUNCTION: STARFLEETOP 0x0046f24b
int tState_Multiplayer::fn_0046f24b( int param_1 )
{
	unsigned int flags = field_2200;
	if ( ( flags & 8 ) && ( flags & 0x10 ) && ( flags & 0x20 ) && ( flags & 0x40 ) && ( flags & 0x80 ) && ( flags & 0x100 ) )
	{
		return 0;
	}
	while ( flags & ( 8 << param_1 ) )
	{
		param_1++;
		if ( param_1 >= 6 )
			param_1 = 0;
	}
	return param_1;
}

#include <string.h>
#include "unsorted/fn_00402fe2_sstream.h"

#include "Tiger/tstringtag.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tNetMsg_kPlayerInfo.h"
#include "unsorted/tNetMsg_kSetPlayerTag.h"
#include "unsorted/tPanelMgr.h"

// The text writer (unsorted/fn_00461000.cpp) and str() (unsorted/fn_0042D000.cpp), called here.
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }
template<> std::string std::stringstream::str() const;

int fn_0042167b( int param_1 );
void fn_004311ec();
int fn_0043244f();
bool fn_00434584();
char fn_0046a713();
char fn_0046a9f3();
void fn_0046aa58();
unsigned int __stdcall fn_00470d1b( tState_Multiplayer *param_1, unsigned int param_2 );
bool fn_00472a84();
int __stdcall FUN_00473141( tState_Multiplayer *param_1 );
char *__stdcall fn_00473194( tState_Multiplayer *param_1 );
long __stdcall FUN_00473792( long param_1 );
void fn_004be365();
void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004cbdae( const char *spec, int index, const char *name, const tString &value, tString &result );
void fn_004d336d( long arg1 );
long fn_004d338b( long arg1 );
long fn_004d3416( long arg1 );
long fn_004d342e( long arg1 );
void fn_004d348d( long arg1 );
void fn_004d34c5( int id, bool enable );
void fn_004d3774( int id );
void fn_004d379f( long arg1 );
bool fn_004d37c1( long arg1 );
char fn_004d37e6( char *arg1, unsigned int arg2 );
void fn_004d3843( char *arg1 );
char __fastcall fn_00529741( char *data );
char __fastcall fn_0052974e( char *data );
C_0060e11e *fn_0060e11e();

// HYPOTHESIS: control numbers, one for each of the six players or of a player's six ships.
extern long g_008484a0[ 6 ];
extern long g_008484e8[ 6 ];
extern long g_00848530[ 6 ];
extern long g_00848548[ 6 ];
extern const char g_00843190[];
extern char g_0096ecf8[];
#include "unsorted/fn_00c7c120_Object.h"

// MATCH-ONLY: these functions ignore the object the original loads into ecx for them, and are claimed
// as plain functions; as fn_0046ed6a_state above, these make a member of each for 0x0046f292.
typedef bool ( tNetControl::*fn_0046f292_net_flag )();
typedef int ( tNetControl::*fn_0046f292_net_count )();
typedef bool ( tState_Multiplayer::*fn_0046f292_flag )();
typedef char *( tState_Multiplayer::*fn_0046f292_ships )( int );
typedef int ( tState_Multiplayer::*fn_0046f292_ship_count )( int );
typedef long ( tState_Multiplayer::*fn_0046f292_team )( long );
typedef unsigned int ( tState_Multiplayer::*fn_0046f292_slot )( int, unsigned int );
inline fn_0046f292_net_flag fn_0046f292_member( void ( *function )() )
{
	union { void ( *function )(); fn_0046f292_net_flag member; } cast;
	cast.function = function;
	return cast.member;
}
inline fn_0046f292_net_flag fn_0046f292_member( bool ( *function )() )
{
	union { bool ( *function )(); fn_0046f292_net_flag member; } cast;
	cast.function = function;
	return cast.member;
}
inline fn_0046f292_net_count fn_0046f292_member( int ( *function )() )
{
	union { int ( *function )(); fn_0046f292_net_count member; } cast;
	cast.function = function;
	return cast.member;
}
inline fn_0046f292_flag fn_0046f292_state( bool ( *function )() )
{
	union { bool ( *function )(); fn_0046f292_flag member; } cast;
	cast.function = function;
	return cast.member;
}
inline fn_0046f292_ships fn_0046f292_state( char *( __stdcall *function )( tState_Multiplayer * ) )
{
	union { char *( __stdcall *function )( tState_Multiplayer * ); fn_0046f292_ships member; } cast;
	cast.function = function;
	return cast.member;
}
inline fn_0046f292_ship_count fn_0046f292_state( int ( __stdcall *function )( tState_Multiplayer * ) )
{
	union { int ( __stdcall *function )( tState_Multiplayer * ); fn_0046f292_ship_count member; } cast;
	cast.function = function;
	return cast.member;
}
inline fn_0046f292_team fn_0046f292_state( long ( __stdcall *function )( long ) )
{
	union { long ( __stdcall *function )( long ); fn_0046f292_team member; } cast;
	cast.function = function;
	return cast.member;
}
inline fn_0046f292_slot fn_0046f292_state( unsigned int ( __stdcall *function )( tState_Multiplayer *, unsigned int ) )
{
	union { unsigned int ( __stdcall *function )( tState_Multiplayer *, unsigned int ); fn_0046f292_slot member; } cast;
	cast.function = function;
	return cast.member;
}

// The members of the two arrays the header keeps as bytes.
#define LOCAL_PLAYER ( *(int *)&field_1f78[ 8 ] )
#define SHOWN_PLAYER ( *(int *)&field_1f78[ 0xc ] )
#define SHIP_SLOT ( *(unsigned int *)&field_1f78[ 0x10 ] )
#define ASKED_PLAYER ( *(int *)&field_1f78[ 0x14 ] )
#define ASKED_TIME ( *(double *)&field_1f78[ 0x18 ] )
#define PLAYER_IDS ( (int *)&field_14[ 0xc ] )
#define PLAYER_RACES ( (int *)&field_14[ 0x24 ] )

// The result is the control's new value.
#define STEP_CONTROL( result, id ) \
	if ( !fn_0046a9f3() ) \
		result = fn_004d3416( id ); \
	else \
		result = fn_004d342e( id )

#define SELECT_RACE( race ) \
	gObject_0092deb4->vfunction38( race ); \
	PLAYER_RACES[ SHOWN_PLAYER ] = race; \
	fn_004715c5( msg.id )

// HYPOTHESIS: runs the controls of the multiplayer setup, then the timers and the events of the
// connection. Not exact: before each of the two "MultiError" 4 and 5 calls the original stores the time
// after both pops, not between them, and its store at +0x8f0 has the index as the first register.
// FUNCTION: STARFLEETOP 0x0046f292
void tState_Multiplayer::vfunction3()
{
	if ( ( gNetControl.*fn_0046f292_member( fn_004311ec ) )() )
	{
		{
			tString text( "" );
			field_938 = text;
		}
		fn_004be365();
	}

	c_0046aa10_message msg;
	while ( fn_0046aa10( &msg ) )
	{
		switch ( msg.id )
		{
		case 0x10005:
		{
			if ( !field_11 )
				return;
			static tObject_0040ce21 marker( "I'm the boss!" );
			if ( ( gNetControl.*fn_0046f292_member( fn_0043244f ) )() <= 0 )
			{
				fn_004729e5( "MultiError", 0 );
				return;
			}
			for ( int i = 0; i < 6; i++ )
			{
				if ( fn_004d338b( g_008484e8[ i ] ) && !fn_004d338b( g_008484a0[ i ] ) )
				{
					tString text;
					fn_004cbd87( "MultiError", 7, text );
					gNetControl.fn_004338f8( text, false, 1 );
					fn_004d33a8( g_00848548[ i ], 1 );
					ASKED_PLAYER = i;
					ASKED_TIME = g_00c7c120.fn_inline_28();
					fn_004d348d( 0x10025 );
					fn_004d336d( 0x10025 );
					return;
				}
			}
			fn_0047328b();
			return;
		}
		case 0x10006:
			if ( fn_004d37c1( 0x10024 ) && field_8f8.m18.mStrLen() )
			{
				fn_004d379f( 0x10024 );
				tString text( "" );
				field_8f8 = text;
				break;
			}
			if ( ( ( gNetControl.*fn_0046f292_member( fn_00434584 ) )() || gNetControl.fn_00434568() ) && field_0c == (int)vfunction13() )
			{
				gObject_0090b730.fn_0060ca42( 0 );
				gNetControl.fn_00431821();
				fn_0046aa58();
				return;
			}
			if ( fn_004717da() )
				break;
			if ( gNetControl.fn_004317c3() && ( gNetControl.*fn_0046f292_member( fn_0043244f ) )() >= 1 )
			{
				fn_004d348d( 0x10027 );
				fn_004d336d( 0x10027 );
				ASKED_TIME = g_00c7c120.fn_inline_28();
				fn_004729e5( "MultiError", 4 );
			}
			else if ( gNetControl.fn_004326a4() == 3 )
			{
				fn_004d348d( 0x10027 );
				fn_004d336d( 0x10027 );
				ASKED_TIME = g_00c7c120.fn_inline_28();
				fn_004729e5( "MultiError", 5 );
			}
			else
			{
				( (tPanelMgr *)this )->fn_00608766();
				fn_0046a713();
				return;
			}
			break;
		case 0x10007:
		{
			int player;
			if ( fn_004d338b( 0x1003d ) == 0 )
				player = LOCAL_PLAYER;
			else
				player = SHOWN_PLAYER;
			char *ships = ( this->*fn_0046f292_state( fn_00473194 ) )( player );
			if ( ships )
			{
				fn_00472d0e( ships + SHIP_SLOT * 0x5c, SHIP_SLOT );
				if ( player != LOCAL_PLAYER )
				{
					char *entry = 0;
					fn_00472e88( &entry, player );
					if ( entry )
						*(int *)( entry + 0x38 ) = gObject_0092deb4->vfunction39();
				}
				( (int (*)[ 6 ])field_d94 )[ player ][ SHIP_SLOT ] = 0;
				fn_00472b2b( player );
				fn_004731cb();
			}
			fn_004715c5( msg.id );
			fn_0047339f();
			break;
		}
		case 0x1001a:
		case 0x1001b:
		case 0x1001c:
		case 0x1001d:
		case 0x1001e:
		case 0x1001f:
			fn_004725e5( msg.id );
			break;
		case 0x10008:
		case 0x10009:
		case 0x1000a:
		case 0x1000b:
		case 0x1000c:
		case 0x1000d:
		{
			int ready = fn_004d338b( msg.id );
			if ( fn_00529741( g_0096ecf8 ) && fn_0052974e( g_0096ecf8 ) )
				ready = 1;
			int index = msg.id - 0x10008;
			switch ( ready )
			{
			case 0:
				fn_004730ba( index, 0 );
				if ( field_11 )
					fn_004d3455( 0x10005 );
				break;
			case 1:
			{
				static tObject_0040ce21 marker( "Ready or not" );
				{
					tString text( "" );
					field_938 = text;
				}
				tString limit( field_3b0[ index ] );
				if ( ( (int *)field_398 )[ index ] > limit.mGetInt32s() )
				{
					fn_004729e5( "MultiError", 1 );
					fn_004d33a8( msg.id, 0 );
					break;
				}
				int ships = ( this->*fn_0046f292_state( FUN_00473141 ) )( index );
				if ( ships == 0 && field_2204 > 0 )
				{
					fn_004729e5( "MultiError", 3 );
					fn_004d33a8( msg.id, 0 );
					break;
				}
				*( LOCAL_PLAYER + &field_8d8[ 0x18 ] ) = fn_0042167b( 0xffff );
				fn_004d348d( 0x10005 );
				fn_004730ba( index, 1 );
				fn_00472ba9( index );
				( (fn_0045d3ad_Object *)&g_0090bed8 )->fn_0045d432( field_d38.m18.mGetInt32s() );
				if ( index == LOCAL_PLAYER )
				{
					gObject_0092deb4->vfunction30( fn_004d338b( g_008484e8[ index ] ) );
					gObject_0092deb4->vfunction32( LOCAL_PLAYER );
				}
				tNetMsg_kPlayerInfo info;
				info.fField4 = PLAYER_IDS[ index ];
				info.fField8 = FUN_0047378b( index );
				info.fFieldC = ( this->*fn_0046f292_state( FUN_00473792 ) )( g_008484b8[ index ] );
				info.fField10 = PLAYER_RACES[ index ];
				info.fField14 = ships;
				info.fField18 = ( (int *)field_398 )[ index ];
				info.fField1C = 1;
				info.fField20 = field_3b0[ index ].m18.mGetInt32s();
				info.fField24 = ( (int *)&field_14[ 0x3c ] )[ index ];
				info.fField28 = ( (int *)&field_14[ 0x54 ] )[ index ];
				info.fField2C = ( (int *)&field_14[ 0x6c ] )[ index ];
				info.fField30 = field_8d8[ 0x18 + index ];
				info.fField34 = 1;
				gNetControl.mQueueMsg( &info, 0x2f, -1, -1.0 );
				fn_00472356();
				break;
			}
			}
			break;
		}
		case 0x10014:
		case 0x10015:
		case 0x10016:
		case 0x10017:
		case 0x10018:
		case 0x10019:
		{
			tNetMsg_kSetPlayerRace race;
			int value;
			STEP_CONTROL( value, msg.id );
			fn_004d33a8( msg.id, value );
			int index = msg.id - 0x10014;
			if ( index == LOCAL_PLAYER )
			{
				gObject_0092deb4->vfunction38( value );
				field_21d0 = value;
				race.field_0x4 = gNetControl.fn_00431c79();
				switch ( field_21d0 )
				{
				case 0:
				case 16:
					g_00898c24->vfunction9( "starrow" );
					break;
				case 1:
					g_00898c24->vfunction9( "dktagh" );
					break;
				case 2:
					g_00898c24->vfunction9( "rom3" );
					break;
				case 3:
					g_00898c24->vfunction9( "lyran" );
					break;
				case 4:
					g_00898c24->vfunction9( "hydran" );
					break;
				case 5:
					g_00898c24->vfunction9( "gorn" );
					break;
				case 6:
					g_00898c24->vfunction9( "isc" );
					break;
				case 7:
					g_00898c24->vfunction9( "mirak" );
					break;
				case 8:
				case 9:
				case 10:
				case 11:
				case 12:
				case 13:
				case 14:
				case 15:
					g_00898c24->vfunction9( "orion" );
					break;
				default:
					g_00898c24->vfunction9( "starrow" );
					break;
				}
				race.field_0x8 = field_21d0;
			}
			else
			{
				char *entry = 0;
				fn_00472e88( &entry, index );
				if ( entry )
					*(int *)( entry + 0x38 ) = value;
				race.field_0x4 = PLAYER_IDS[ index ];
				race.field_0x8 = value;
			}
			race.field_0xc = g_008949a0.fn_005e8f25();
			race.field_0x10 = gObject_0096ed60.fn_0052c39f();
			race.field_0x14 = g_008f5340.fn_0042d5ff();
			gNetControl.mQueueMsg( &race, 0x34, -1, -1.0 );
			fn_004730ba( index, 0 );
			field_1f78[ 0 ] = 1;
			break;
		}
		case 0x1000e:
		case 0x1000f:
		case 0x10010:
		case 0x10011:
		case 0x10012:
		case 0x10013:
		{
			if ( ( field_2200 & 0x1f8 ) == 0x1f8 )
				break;
			tNetMsg_kSetPlayerTag tag;
			int value;
			STEP_CONTROL( value, msg.id );
			int index = msg.id - 0x1000e;
			value = fn_0046f24b( value );
			fn_004d33a8( msg.id, value );
			if ( index == LOCAL_PLAYER )
				tag.field_0x4 = gNetControl.fn_00431c79();
			else
			{
				char *entry = 0;
				fn_00472e88( &entry, index );
				if ( entry )
					*(int *)( entry + 0x30 ) = value;
				tag.field_0x4 = PLAYER_IDS[ index ];
			}
			tag.field_0x8 = value;
			gNetControl.mQueueMsg( &tag, 0x2c, -1, -1.0 );
			fn_004730ba( index, 0 );
			break;
		}
		case 0x10020:
		{
			tString text( field_8f8 );
			if ( text.mStrLen() )
			{
				char *typed = text.mCharStr( 0 );
				if ( stricmp( typed, "/HELP" ) == 0 )
					field_1fa0[ 0 ] = 1;
				else
					// MATCH-ONLY: the byte passed as it is, with no test for zero.
					gNetControl.fn_004338f8( text, *(bool *)&field_10, 0 );
				field_8f8 = tString( "" );
			}
			fn_004d3774( 0x10024 );
			int player = gNetControl.fn_00431c79();
			if ( player - 1 >= 0 )
			{
				tString name( field_98[ player - 1 ] );
				gNetControl.fn_00433fdc( player, name.mCharStr( 0 ) );
				gObject_0092deb4->vfunction4( name );
			}
			if ( gNetControl.fn_004317c3() )
			{
				for ( int i = 0; i < *(int *)&field_1f78[ 4 ]; i++ )
				{
					fn_00473243( i, field_758[ i ].m18.mGetInt32s() );
					if ( fn_004d338b( g_008484e8[ i ] ) == 1 )
					{
						tString name( field_5d8[ i ] );
						gNetControl.fn_00433fdc( PLAYER_IDS[ i ], name.mCharStr( 0 ) );
						char *entry;
						fn_00472e88( &entry, i );
						if ( entry )
							*(tString *)entry = name;
					}
				}
			}
			fn_00470d4c();
			break;
		}
		case 0x10021:
			field_10 = (unsigned char)fn_004d3416( msg.id );
			break;
		case 0x10028:
		case 0x10029:
		case 0x1002a:
		{
			fn_004d3306( (long)"systemicons" );
			fn_004d31b2( (long)"systemicons", 0 );
			fn_004d3340( "systemicons" );
			static tObject_0040ce21 marker( "Load fleet" );
			int player;
			if ( fn_004d338b( 0x1003d ) == 0 )
				player = LOCAL_PLAYER;
			else
				player = SHOWN_PLAYER;
			fn_004730ba( player, 0 );
			SHIP_SLOT = ( this->*fn_0046f292_state( fn_00470d1b ) )( player, msg.id - 0x10028 );
			fn_004715c5( msg.id );
			tString text;
			fn_004cbdae( "SelectShip", 0, "playerName", field_98[ player ], text );
			break;
		}
		case 0x1003e:
			SELECT_RACE( 0 );
			break;
		case 0x1003f:
			SELECT_RACE( 1 );
			break;
		case 0x10040:
			SELECT_RACE( 2 );
			break;
		case 0x10041:
			SELECT_RACE( 3 );
			break;
		case 0x10042:
			SELECT_RACE( 4 );
			break;
		case 0x10043:
			SELECT_RACE( 5 );
			break;
		case 0x10044:
			SELECT_RACE( 6 );
			break;
		case 0x10045:
			SELECT_RACE( 7 );
			break;
		case 0x10046:
			SELECT_RACE( 8 );
			break;
		case 0x10047:
			SELECT_RACE( 9 );
			break;
		case 0x10048:
			SELECT_RACE( 10 );
			break;
		case 0x10049:
			SELECT_RACE( 11 );
			break;
		case 0x1004a:
			SELECT_RACE( 12 );
			break;
		case 0x1004b:
			SELECT_RACE( 13 );
			break;
		case 0x1004c:
			SELECT_RACE( 14 );
			break;
		case 0x1004d:
			SELECT_RACE( 15 );
			break;
		case 0x1002b:
		case 0x1002c:
		case 0x1002d:
		{
			int player;
			if ( fn_004d338b( 0x1003d ) == 0 )
				player = LOCAL_PLAYER;
			else
				player = SHOWN_PLAYER;
			char *ships = ( this->*fn_0046f292_state( fn_00473194 ) )( player );
			if ( ships )
			{
				ships[ ( msg.id - 0x1002b ) * 0x5c ] = (char)fn_004d338b( msg.id );
				fn_00472b2b( player );
				fn_004730ba( player, 0 );
			}
			fn_0047339f();
			fn_00472ba9( player );
			break;
		}
		case 0x10031:
		case 0x10032:
		case 0x10033:
		case 0x10034:
		case 0x10035:
		case 0x10036:
		{
			int index = msg.id - 0x10031;
			if ( fn_004d338b( g_00848548[ index ] ) == 1 )
			{
				ASKED_PLAYER = index;
				ASKED_TIME = g_00c7c120.fn_inline_28();
			}
			else if ( ASKED_PLAYER > 0 )
			{
				static tObject_0040ce21 marker( "You are out" );
				tString name( field_98[ index ] );
				tString text;
				fn_004cbdae( "RejectPlayer", 0, "playerName", name, text );
				gNetControl.fn_004338f8( text, *(bool *)&field_10, 1 );
				fn_00473302( PLAYER_IDS[ index ] );
				gNetControl.fn_00433fca( PLAYER_IDS[ index ] );
				ASKED_PLAYER = -1;
			}
			break;
		}
		case 0x10037:
		case 0x10038:
		case 0x10039:
		case 0x1003a:
		case 0x1003b:
		case 0x1003c:
		{
			static tObject_0040ce21 marker( "more money?" );
			fn_00470d4c();
			SHOWN_PLAYER = msg.id - 0x10037;
			fn_004d33a8( 0x10037, 0 );
			fn_004d33a8( 0x10038, 0 );
			fn_004d33a8( 0x10039, 0 );
			fn_004d33a8( 0x1003a, 0 );
			fn_004d33a8( 0x1003b, 0 );
			fn_004d33a8( 0x1003c, 0 );
			for ( int i = 0; i < sizeof( g_00848530 ) / sizeof( g_00848530[ 0 ] ); i++ )
			{
				field_978[ i ] = tString( "" );
				field_af8[ i ] = tString( "" );
				fn_004d33a8( g_00848530[ i ], 0 );
				fn_004d34c5( g_00848530[ i ], true );
			}
			fn_004d33a8( msg.id, 1 );
			fn_004d33a8( 0x1003d, SHOWN_PLAYER != 0 );
			int player;
			if ( fn_004d338b( 0x1003d ) == 0 )
				player = LOCAL_PLAYER;
			else
				player = SHOWN_PLAYER;
			char *ships = ( this->*fn_0046f292_state( fn_00473194 ) )( player );
			if ( ships )
			{
				for ( unsigned int k = 0; k < 6; k++ )
					fn_00472deb( ships + k * 0x5c, k );
			}
			fn_0047339f();
			break;
		}
		case 0x10025:
		{
			static tObject_0040ce21 marker( "We are not playing with you" );
			for ( int i = 0; i < *(int *)&field_1f78[ 4 ]; i++ )
			{
				if ( fn_004d338b( g_008484a0[ i ] ) == 0 )
				{
					int player = PLAYER_IDS[ i ];
					fn_00473302( player );
					gNetControl.fn_00433fca( player );
				}
			}
			fn_0047328b();
			break;
		}
		case 0x10026:
		{
			int color = fn_004d338b( msg.id );
			gObject_0092deb4->vfunction66( g_00847e5c[ color ] );
			g_p008cc580->vfunction6( "UI", "ChatColor", color );
			break;
		}
		case 0x10052:
		case 0x10053:
		case 0x10054:
		case 0x10055:
			fn_004715c5( msg.id );
			break;
		case 0x1004e:
		{
			tShipUI *ui = &field_e64;
			do
			{
				ui->fn_004cd2c9();
			} while ( !fn_00473049( &ui->m_0c[ ui->m_100c ] ) );
			ui->fn_004cd739();
			break;
		}
		case 0x1004f:
		{
			tShipUI *ui = &field_e64;
			do
			{
				ui->fn_004cd2f6();
			} while ( !fn_00473049( &ui->m_0c[ ui->m_100c ] ) );
			ui->fn_004cd739();
			break;
		}
		case 0x10050:
			fn_00470c38( 4 );
			field_e64.fn_004cd739();
			break;
		case 0x10051:
			fn_00470b59( 4 );
			field_e64.fn_004cd739();
			break;
		case 0x10062:
		{
			field_220c = fn_004d338b( 0x1003d );
			int player;
			if ( field_220c == 0 )
				player = LOCAL_PLAYER;
			else
				player = SHOWN_PLAYER;
			tString limit( field_3b0[ player ] );
			int credit = limit.mGetInt32s() - ( (int *)field_398 )[ player ];
			if ( credit < 0 )
				credit = 0;
			gObject_0092deb4->vfunction102( credit );
			for ( unsigned int i = 0; i < 6; i++ )
				gObject_0092deb4->vfunction22( ( (int (*)[ 6 ])field_d94 )[ player ][ i ], i );
			fn_004730ba( player, 0 );
			if ( player != LOCAL_PLAYER )
				gObject_0092deb4->vfunction110( PLAYER_IDS[ player ] );
			tString text;
			fn_004cbdae( "SelectShip", 0, "playerName", field_98[ LOCAL_PLAYER ], text );
			gNetControl.fn_004338f8( text, false, 1 );
			field_21fc = 1;
			fn_00469e0c( "SupplyDock" );
			break;
		}
		case 0x10003:
		{
			char buffer[ 500 ];
			if ( fn_004d37e6( buffer, sizeof( buffer ) ) && fn_004d37c1( 0x10024 ) )
			{
				tString text( buffer );
				field_8f8 = text;
			}
			break;
		}
		case 0x10004:
		{
			tString text;
			if ( fn_004d37c1( 0x10024 ) )
				text = field_8f8;
			fn_004d3843( text.mCharStr( 0 ) );
			break;
		}
		case 0x102:
			gObject_0090b730.fn_0060ca42( 0 );
			gNetControl.fn_00431821();
			( (tPanelMgr *)this )->fn_00608766();
			fn_0046aa58();
			return;
		case 0x10027:
			if ( ( gNetControl.*fn_0046f292_member( fn_00434584 ) )() || gNetControl.fn_00434568() )
			{
				gObject_0090b730.fn_0060ca42( 0 );
				gNetControl.fn_00431821();
				fn_0046aa58();
			}
			else
			{
				( (tPanelMgr *)this )->fn_00608766();
				fn_0046a713();
			}
			return;
		default:
			tGameState::vfunction18( (int *)&msg );
			break;
		}
	}

	unsigned int now = (unsigned int)g_00c7c120.fn_inline_28();
	if ( field_1f78[ 0 ] )
	{
		if ( ( this->*fn_0046f292_state( fn_00472a84 ) )() )
		{
			if ( !fn_004734c7() )
				return;
			fn_00470e13();
		}
		fn_00472161();
	}
	if ( ASKED_TIME != 0.0 && now > ASKED_TIME + 10000000.0 )
	{
		if ( ASKED_PLAYER >= 0 )
		{
			fn_004d33a8( g_00848548[ ASKED_PLAYER ], 0 );
			ASKED_PLAYER = -1;
			ASKED_TIME = 0.0;
		}
		fn_004d3455( 0x10025 );
		fn_004d3455( 0x10027 );
		tString text( "" );
		field_938 = text;
	}
	if ( field_1f98 != 0.0 && now > field_1f98 + 2000000.0 )
	{
		c_0046aa10_message leave;
		leave.id = 0x10027;
		field_1f98 = 0.0;
		fn_0046aa2b( &leave );
		return;
	}
	if ( field_1fa0[ 0 ] )
	{
		field_1fa0[ 0 ] = 0;
		C_0060e11e *script = fn_0060e11e();
		tStringGroupTag tag( "MultiEntry" );
		std::stringstream stream;
		tString text( tag.mGetString( 0 ) );
		// HYPOTHESIS: a std::string at +0x34 of the script, which its header keeps as bytes.
		stream << ( (const std::string *)&script->m_14[ 0x34 - 0x14 ] )->c_str() << g_00843190 << text.mCharStr( 0 );
		std::string line = stream.str();
		fn_00472a28( line.c_str() );
	}
	if ( fn_00529741( g_0096ecf8 ) && fn_0052974e( g_0096ecf8 ) && !field_12 )
	{
		c_0046aa10_message ready;
		field_12 = 1;
		ready.id = gNetControl.fn_00431c79() + 0x10007;
		fn_0046aa2b( &ready );
	}
}

#undef LOCAL_PLAYER
#undef SHOWN_PLAYER
#undef SHIP_SLOT
#undef ASKED_PLAYER
#undef ASKED_TIME
#undef PLAYER_IDS
#undef PLAYER_RACES
#undef STEP_CONTROL
#undef SELECT_RACE

// FUNCTION: STARFLEETOP 0x00470b59
void tState_Multiplayer::fn_00470b59( unsigned char param_1 )
{
	if ( param_1 > 0 )
	{
		do
		{
			if ( field_d90 == 4 )
			{
				field_d90 = 0;
				fn_004d33a8( 0x10063, 0 );
			}
			else if ( field_d90 == 3 )
			{
				field_d90 = 4;
				fn_004d33a8( 0x10063, 3 );
			}
			else if ( field_d90 == 2 )
			{
				field_d90 = 3;
				fn_004d33a8( 0x10063, 2 );
			}
			else if ( field_d90 == 0 )
			{
				field_d90 = 2;
				fn_004d33a8( 0x10063, 1 );
			}
			tShipUI *p = &field_e64;
			// MATCH-ONLY: the callee takes four words (ret 0x10); tShipUI.h declares three.
			void ( tShipUI::*f )( int, int, int, int ) = (void ( tShipUI::* )( int, int, int, int ))&tShipUI::fn_004cd1db;
			( p->*f )( gObject_0092deb4->vfunction39(), field_d90, (int)"HULL_TEMPLATE", field_0c );
			do
			{
				if ( fn_00473049( &p->m_0c[ p->m_100c ] ) )
					break;
				p->fn_004cd2f6();
			} while ( field_e64.m_100c != 0 );
			if ( fn_00473049( &p->m_0c[ p->m_100c ] ) )
				return;
			param_1--;
		} while ( param_1 != 0 );
	}
}

// FUNCTION: STARFLEETOP 0x00470c38
void tState_Multiplayer::fn_00470c38( unsigned char param_1 )
{
	if ( param_1 > 0 )
	{
		do
		{
			if ( field_d90 == 4 )
			{
				field_d90 = 3;
				fn_004d33a8( 0x10063, 2 );
			}
			else if ( field_d90 == 3 )
			{
				field_d90 = 2;
				fn_004d33a8( 0x10063, 1 );
			}
			else if ( field_d90 == 2 )
			{
				field_d90 = 0;
				fn_004d33a8( 0x10063, 0 );
			}
			else if ( field_d90 == 0 )
			{
				field_d90 = 4;
				fn_004d33a8( 0x10063, 3 );
			}
			tShipUI *p = &field_e64;
			// MATCH-ONLY: the callee takes four words (ret 0x10); tShipUI.h declares three.
			void ( tShipUI::*f )( int, int, int, int ) = (void ( tShipUI::* )( int, int, int, int ))&tShipUI::fn_004cd1db;
			( p->*f )( gObject_0092deb4->vfunction39(), field_d90, (int)"HULL_TEMPLATE", field_0c );
			do
			{
				if ( fn_00473049( &p->m_0c[ p->m_100c ] ) )
					break;
				p->fn_004cd2f6();
			} while ( field_e64.m_100c != 0 );
			if ( fn_00473049( &p->m_0c[ p->m_100c ] ) )
				return;
			param_1--;
		} while ( param_1 != 0 );
	}
}

char *__stdcall fn_00473194( tState_Multiplayer *param_1 );

// FUNCTION: STARFLEETOP 0x00470d1b
unsigned int __stdcall fn_00470d1b( tState_Multiplayer *param_1, unsigned int param_2 )
{
	int *p = (int *)fn_00473194( param_1 );
	if ( p != 0 )
	{
		unsigned int i;
		for ( i = 0, p += 1; i < 6; i++, p += 0x17 )
		{
			if ( (int)i < (int)param_2 && *p == -1 )
				return i;
		}
	}
	return param_2;
}

long fn_004d338b( long arg1 );

// HYPOTHESIS: a table of pointers the new object is entered in.
extern char **g_0090b73c;

// FUNCTION: STARFLEETOP 0x00470d4c
void tState_Multiplayer::fn_00470d4c()
{
	char *p;
	if ( !fn_004d338b( 0x1003d ) )
		p = field_1fa4;
	else
	{
		char *entry;
		int index = fn_00472e88( &entry, *(int *)&field_1f78[ 0xc ] );
		if ( !entry )
			goto done;
		p = entry + 0x40;
		g_0090b73c[ index ] = entry;
	}
	if ( p )
	{
		unsigned int i;
		char *dst = p + 0x30;
		tValueI< tString > *src = field_af8;
		for ( i = 0; i < 6; i++, src++, dst += 0x5c )
		{
			*(tString *)dst = *src;
			if ( p == field_1fa4 )
			{
				gObject_0092deb4->vfunction20( *(tString *)dst, i );
			}
		}
	}
done:
	fn_00472356();
}

#include <stdio.h>
#include <stdlib.h>

#include "unsorted/c_0043127f_node.h"

int fn_0043244f();
void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004d348d( long arg1 );
void fn_004d34c5( int id, bool enable );
void fn_004d34e8( long name, long group, char enable );
bool fn_004d37c1( long arg1 );

// HYPOTHESIS: control numbers and names, one for each of the six players.
extern long g_008484a0[ 6 ];
extern long g_008484d0[ 6 ];
extern long g_008484e8[ 6 ];
extern long g_00848548[ 6 ];
extern long g_00848560[ 6 ];
extern long g_00848590[ 6 ];
extern const char *g_008485a8[ 6 ];
extern const char *g_008485c0[ 6 ];
extern const char *g_008485d8[ 6 ];
// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

// MATCH-ONLY: as fn_0046ed6a_net above, for a function that returns an int.
typedef int ( tNetControl::*fn_00470e13_net_method )();
inline fn_00470e13_net_method fn_00470e13_net( int ( *function )() )
{
	union
	{
		int ( *function )();
		fn_00470e13_net_method member;
	} cast;
	cast.function = function;
	return cast.member;
}

// HYPOTHESIS: shows the players there are, or why there are none.
// FUNCTION: STARFLEETOP 0x00470e13
void tState_Multiplayer::fn_00470e13()
{
	static tObject_0040ce21 marker( "who are you guys?" );

	if ( ( gNetControl.*fn_00470e13_net( fn_0043244f ) )() <= 0 && !gNetControl.fn_004317c3() )
	{
		tString text;
		fn_004cbd87( "JoinStatus", 1, text );
		fn_004be461();
		field_938 = text;
		field_1f98 = g_00c7c148;
		return;
	}
	if ( gNetControl.fn_00433dde() )
	{
		tString text;
		fn_004cbd87( "JoinStatus", 7, text );
		fn_004be461();
		field_938 = text;
		field_1f98 = g_00c7c148;
		return;
	}

	int count = 0;
	c_0043127f_node *first = gNetControl.fn_00431551();
	int i;
	// The original empties the first name six times.
	for ( i = 0; i < 6; i++ )
	{
		tString text( "" );
		field_98[ 0 ] = text;
	}

	for ( c_0043127f_node *node = first; node; node = node->next, count++ )
	{
		char number[ 12 ];
		C_00472518 &settings = gObject_0090b730.fn_0060c97e();
		_itoa( settings.m_08, number, 10 );
		int player = node->field_68;
		int index = player - 1;	// MATCH-ONLY: used once; it puts the node in edi and the player in ebx
		tString name( node->field_4 );
		if ( !fn_004d37c1( player + 0x10069 ) )
		{
			field_98[ player - 1 ] = name;
			fn_004d33a8( g_008484e8[ player - 1 ], 2 );
		}
		( (int *)&field_14[ 0xc ] )[ player - 1 ] = player;
		if ( node->field_94 )
		{
			fn_004d33a8( g_008484e8[ player - 1 ], 2 );
			fn_004d34e8( (long)g_008485a8[ player - 1 ], field_0c, 1 );
		}
		else
			fn_004d33a8( g_008484e8[ player - 1 ], 1 );
		( (int *)&field_14[ 0x24 ] )[ player - 1 ] = node->field_7C;
		fn_004d33a8( player + 0x10013, ( (int *)&field_14[ 0x24 ] )[ player - 1 ] );
		( (int *)&field_14[ 0x3c ] )[ player - 1 ] = node->field_9C;
		( (int *)&field_14[ 0x54 ] )[ player - 1 ] = node->field_A0;
		( (int *)&field_14[ 0x6c ] )[ player - 1 ] = node->field_A4;
		field_8d8[ 0x18 + index ] = node->field_6E;
		fn_004d33a8( g_008484b8[ player - 1 ], fn_0046f24b( node->field_74 ) );
		fn_004d33a8( g_008484a0[ player - 1 ], node->field_6C );
		( (int *)field_398 )[ player - 1 ] = node->field_84;
		if ( node->field_90 > 0 )
			_itoa( node->field_90, number, 10 );
		{
			tString text( number );
			field_3b0[ player - 1 ] = text;
		}
		field_530[ player - 1 ] = (long)node->field_88;
		( (int *)field_8d8 )[ player - 1 ] = node->field_80;
		if ( gObject_0092deb4->vfunction58() == player )
		{
			if ( ( field_2200 & 0x1f8 ) != 0x1f8 )
			{
				fn_004d34e8( (long)g_008485c0[ player - 1 ], field_0c, 0 );
				fn_004d34e8( (long)g_008485d8[ player - 1 ], field_0c, 0 );
			}
			fn_004d34c5( g_008484a0[ player - 1 ], false );
			*(int *)&field_1f78[ 8 ] = player - 1;
			( (int *)&field_14[ 0x24 ] )[ player - 1 ] = gObject_0092deb4->vfunction39();
			( (int *)&field_14[ 0x3c ] )[ player - 1 ] = g_008949a0.fn_005e8f25();
			( (int *)&field_14[ 0x54 ] )[ player - 1 ] = gObject_0096ed60.fn_0052c39f();
			( (int *)&field_14[ 0x6c ] )[ player - 1 ] = g_008f5340.fn_0042d5ff();
		}
		if ( field_11 )
		{
			fn_004d348d( g_00848590[ player - 1 ] );
			if ( !fn_004d37c1( g_00848590[ player - 1 ] ) )
			{
				tString text( number );
				field_758[ player - 1 ] = text;
			}
			if ( gObject_0092deb4->vfunction58() != player )
			{
				if ( node->field_94 )
					fn_004d348d( g_00848548[ player - 1 ] );
				else
				{
					fn_004d348d( g_00848560[ player - 1 ] );
					fn_004d348d( g_00848560[ 0 ] );
					field_5d8[ player - 1 ] = name;
					fn_004d34e8( (long)g_008485c0[ player - 1 ], field_0c, 0 );
					fn_004d34e8( (long)g_008485d8[ player - 1 ], field_0c, 0 );
					fn_004d34c5( g_008484a0[ player - 1 ], false );
				}
			}
		}
	}

	*(int *)&field_1f78[ 4 ] = count;
	for ( i = 0; i < *(int *)&field_1f78[ 4 ]; i++ )
	{
		if ( i == *(int *)&field_1f78[ 8 ] || ( field_11 && fn_004d338b( g_008484e8[ i ] ) == 1 ) )
		{
			fn_004d348d( g_008484d0[ i ] );
			char limit[ 16 ];
			sprintf( limit, "%d", ( (int *)field_398 )[ i ] );
			tString text( limit );
			field_218[ i ] = text;
		}
		else
		{
			if ( field_14[ 9 ] & 1 )
				fn_004d3455( g_008484d0[ i ] );
			else
				fn_004d348d( g_008484d0[ i ] );
			if ( field_14[ 9 ] & 2 )
			{
				tString text( "???" );
				field_218[ i ] = text;
			}
			else
			{
				char limit[ 16 ];
				sprintf( limit, "%d", ( (int *)field_398 )[ i ] );
				tString text( limit );
				field_218[ i ] = text;
			}
		}
	}
	fn_00472356();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004714b6 _$E37

// HYPOTHESIS: the section and key strings at 0x0083a2fc and 0x00849144 (their text is not recovered).
extern char g_sz0083a2fc[];
extern char g_sz00849144[];
char *_itoa( int value, char *str, int radix );

// FUNCTION: STARFLEETOP 0x004714b7
void tState_Multiplayer::vfunction6( int param_1 )
{
	static int value = g_p008cc580->vfunction5( g_sz0083a2fc, g_sz00849144, 0 );
	if ( value > 0 )
	{
		char buffer[ 50 ];
		double now = ( (fn_00432316_owner *)&gNetControl )->fn_00432316();
		_itoa( (int)now, buffer, 10 );
		tString text( buffer );
		field_e24 = text;
	}
}

#include "unsorted/c_0046aa10_msg.h"

bool fn_0046a9e2();

// FUNCTION: STARFLEETOP 0x0047156b
void tState_Multiplayer::vfunction15( c_0046aa10_message *param_1 )
{
	switch ( param_1->m_04 )
	{
	case 'C':
	case 'c':
		if ( fn_0046a9e2() )
			param_1->id = 0x10004;
		break;
	case 'V':
	case 'v':
		if ( fn_0046a9e2() )
			param_1->id = 0x10003;
		break;
	case 0x102:
		param_1->id = 0x10020;
		break;
	case 0x103:
		param_1->id = 0x10006;
		break;
	}
}
