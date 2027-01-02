// Unit:      unsorted/fn_00471000.cpp
// Functions: 0x004715c5 to 0x00471f15, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include <vector>

#include "unsorted/C_004729a6.h"
#include "unsorted/tState_Multiplayer.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_0047da06_slots.h"
#include "unsorted/s_00844ed0_entry.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"

void fn_0046aa58();
void fn_0046f160();
int __stdcall FUN_0047301e( int param_1 );
void fn_004be365();
void fn_004d32c4( const char *name );
void fn_004d3306( long arg1 );
void fn_004d3331( const char *name );
void fn_004d3340( const char *name );
long fn_004d338b( long arg1 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d3455( long arg1 );
void fn_004d346f( const char *name, const char *group );
void fn_004d34c5( int id, bool enable );
void fn_004d34e8( long name, long group, char enable );
void fn_004d35ac( tValueBase *value, const char *name );
tValueBase *fn_004d35bf( const char *name, bool del );
void fn_004d35e3( const char *name, const char *group, int n );
void fn_004d35fa( const char *name );

extern const char *g_00847e98;	// "shipHull"
// HYPOTHESIS: the control names the state registers, and the names its value objects bind to, one
// for each of the six players.
extern s_00844ed0_entry g_00847ea0[ 76 ];
extern const char *g_00848410[ 6 ];
extern const char *g_00848428[ 6 ];
extern const char *g_00848440[ 6 ];
extern const char *g_00848458[ 6 ];
extern const char *g_00848470[ 6 ];
extern const char *g_00848488[ 6 ];
// HYPOTHESIS: each player's control number, and the names of three controls for each.
extern long g_008484a0[ 6 ];
extern const char *g_008485a8[ 6 ];
extern const char *g_008485c0[ 6 ];
extern const char *g_008485d8[ 6 ];
extern const char *g_00847e78;	// HYPOTHESIS: the name of the "HostSettings" control group
// HYPOTHESIS: control numbers and names, one for each of the six players or of a player's six ships.
extern long g_008484b8[ 6 ];
extern long g_008484e8[ 6 ];
extern long g_00848500[ 6 ];
extern long g_00848518[ 6 ];
extern long g_00848530[ 6 ];
extern long g_00848548[ 6 ];
extern long g_00848560[ 6 ];
extern long g_00848578[ 6 ];
extern long g_00848590[ 6 ];
extern const char *g_008485f0[ 6 ];
extern const char *g_00848608[ 6 ];

namespace tState_Namespace_Multiplayer
{

// MATCH-ONLY: 0x0047301e ignores the object 0x004715c5 loads into ecx for it, and is claimed as a
// plain function; this makes a member of it, so that the call loads it.
typedef int ( tState_Multiplayer::*fn_004715c5_method )( int );
inline fn_004715c5_method fn_004715c5_member( int ( __stdcall *function )( int ) )
{
	union
	{
		int ( __stdcall *function )( int );
		fn_004715c5_method member;
	} cast;
	cast.function = function;
	return cast.member;
}

// FUNCTION: STARFLEETOP 0x004715c5
void tState_Multiplayer::fn_004715c5( int param_1 )
{
	fn_004d3340( (const char *)field_0c );
	( (fn_00571a58_owner *)&field_1f68 )->fn_00571a69( (int)&field_0c );
	switch ( param_1 )
	{
	case 0x10052:
	case 0x10053:
	case 0x10054:
	case 0x10055:
		fn_00472f2e( ( this->*fn_004715c5_member( FUN_0047301e ) )( param_1 ) );
		break;
	case 0x10028:
	case 0x10029:
	case 0x1002a:
		if ( fn_004d338b( 0x1003d ) == 0 )
			fn_00472f2e( ( this->*fn_004715c5_member( FUN_0047301e ) )( 0x10055 ) );
		else
		{
			char *entry = 0;
			fn_00472e88( &entry, *(int *)&field_1f78[ 0xc ] );
			if ( entry )
				reinterpret_cast<fn_0047da06_slots *>( gObject_0092deb4 )->vfunction38( *(int *)( entry + 0x38 ) );
			fn_00472f2e( ( this->*fn_004715c5_member( FUN_0047301e ) )( 0x10055 ) );
		}
		break;
	case 0x1003e:
	case 0x1003f:
	case 0x10040:
	case 0x10041:
	case 0x10042:
	case 0x10043:
		fn_00472f2e( ( this->*fn_004715c5_member( FUN_0047301e ) )( 0x10055 ) );
		break;
	case 0x10007:
		field_0c = (int)vfunction13();
		fn_004d3331( (const char *)field_0c );
		break;
	}
	if ( field_0c == (int)vfunction13() )
	{
		fn_004d32c4( "VesselLibrary" );
		fn_004d32c4( g_00847e98 );
		fn_004d32c4( "VesselRace" );
		fn_004716c1();
	}
}

// MATCH-ONLY: 0x0046f160 ignores the object 0x004716c1 loads into ecx for it, and is claimed as a
// plain function; this makes a member of it, so that the call loads it.
typedef void ( tState_Multiplayer::*fn_004716c1_method )();
inline fn_004716c1_method fn_004716c1_member( void ( *function )() )
{
	union
	{
		void ( *function )();
		fn_004716c1_method member;
	} cast;
	cast.function = function;
	return cast.member;
}

// HYPOTHESIS: sets the controls of the main screen and empties the help text.
// FUNCTION: STARFLEETOP 0x004716c1
void tState_Multiplayer::fn_004716c1()
{
	int i;
	field_1fa0[ 0 ] = 1;
	gObject_0092deb4->vfunction38( field_21d0 );
	if ( !field_11 )
		fn_004d3340( g_00847e78 );
	else
	{
		for ( i = 0; i < 6; i++ )
		{
			fn_004d3455( g_00848548[ i ] );
			fn_004d3455( g_00848560[ i ] );
			fn_004d3455( g_00848590[ i ] );
		}
		if ( fn_004d338b( g_008484a0[ 0 ] ) != 1 )
		{
			fn_004d3455( 0x10005 );
			fn_004d3455( 0x10025 );
		}
	}
	for ( i = 0; i < 6; i++ )
	{
		fn_004d346f( g_008485f0[ i ], (const char *)field_0c );
		fn_004d346f( g_00848608[ i ], (const char *)field_0c );
	}
	fn_00470e13();
	{
		tString text( "" );
		field_938 = text;
	}
	fn_004be365();
	( this->*fn_004716c1_member( fn_0046f160 ) )();
}

// FUNCTION: STARFLEETOP 0x004717da
bool tState_Multiplayer::fn_004717da()
{
	static tObject_0040ce21 marker( "no regrets" );

	if ( field_0c == (int)vfunction13() )
		return false;
	fn_004d3306( field_0c );
	if ( ( (std::vector< void * > *)&field_1f68 )->empty() )
		return false;
	field_0c = (int)*( field_1f68.m_last - 1 );
	( (std::vector< void * > *)&field_1f68 )->pop_back();
	fn_004d3331( (const char *)field_0c );
	if ( field_0c == (int)vfunction13() )
		fn_004716c1();
	else if ( gNetControl.fn_00434568() )
	{
		gObject_0090b730.fn_0060ca42( 0 );
		gNetControl.fn_00431821();
		fn_0046aa58();
	}
	return true;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004718a1 _$E3

// FUNCTION: STARFLEETOP 0x004718a2
void tState_Multiplayer::fn_004718a2()
{
	int i;
	for ( i = 0; i < 76; i++ )
		fn_004d35e3( g_00847ea0[ i ].name, g_00847ea0[ i ].group, 0 );
	for ( i = 0; i < 6; i++ )
	{
		fn_004d35ac( &field_530[ i ], g_00848488[ i ] );
		fn_004d35ac( &field_98[ i ], g_00848410[ i ] );
		fn_004d35ac( &field_218[ i ], g_00848428[ i ] );
		fn_004d35ac( &field_3b0[ i ], g_00848440[ i ] );
		fn_004d35ac( &field_5d8[ i ], g_00848470[ i ] );
		fn_004d35ac( &field_758[ i ], g_00848458[ i ] );
	}

	field_8f8 = tString( "" );
	field_938 = tString( "" );

	fn_004d35ac( &field_8f8, "ChatText" );
	fn_004d35ac( &field_938, "MultiplayerHelp" );
	fn_004d35ac( &field_e24, "SessionTime" );
	fn_004d35ac( &field_c78, "SessionName" );
	fn_004d35ac( &field_cb8, "Scenario" );
	fn_004d35ac( &field_cf8, "NumOfMaxPlayers" );
	fn_004d35ac( &field_d38, "GameSpeed" );

	for ( unsigned int n = 1; n <= 6; n++ )
	{
		char type[ 20 ];
		sprintf( type, "FleetType%d", n );
		fn_004d35ac( &field_978[ n - 1 ], type );
		char name[ 20 ];
		sprintf( name, "FleetName%d", n );
		fn_004d35ac( &field_af8[ n - 1 ], name );
	}
	field_21cc = -1;
}

}	// namespace tState_Namespace_Multiplayer

// FUNCTION: STARFLEETOP 0x00471a9a
void fn_00471a9a()
{
	int i;
	for ( i = 0; i < 76; i++ )
		fn_004d35fa( g_00847ea0[ i ].group );
	for ( i = 0; i < 6; i++ )
	{
		fn_004d35bf( g_00848488[ i ], false );
		fn_004d35bf( g_00848410[ i ], false );
		fn_004d35bf( g_00848428[ i ], false );
		fn_004d35bf( g_00848440[ i ], false );
		fn_004d35bf( g_00848470[ i ], false );
		fn_004d35bf( g_00848458[ i ], false );
	}

	fn_004d35bf( "ChatText", false );
	fn_004d35bf( "MultiplayerHelp", false );
	fn_004d35bf( "CurrentCredit", false );
	fn_004d35bf( "CurrentBPV", false );
	fn_004d35bf( "SessionTime", false );
	fn_004d35bf( "SessionName", false );
	fn_004d35bf( "Scenario", false );
	fn_004d35bf( "NumOfMaxPlayers", false );
	fn_004d35bf( "GameSpeed", false );

	for ( unsigned int n = 1; n <= 6; n++ )
	{
		char type[ 20 ];
		sprintf( type, "FleetType%d", n );
		fn_004d35bf( type, false );
		char name[ 20 ];
		sprintf( name, "FleetName%d", n );
		fn_004d35bf( name, false );
	}
	for ( i = 1; i <= 6; i++ )
	{
		char name[ 20 ];
		sprintf( name, "MaxBPV%d", i );
		fn_004d35bf( name, false );
	}
}

namespace tState_Namespace_Multiplayer
{

// HYPOTHESIS: sets the controls for the players there are; before field_21fc is set it also
// empties the player's six ships.
// FUNCTION: STARFLEETOP 0x00471be3
void tState_Multiplayer::fn_00471be3()
{
	int i;
	if ( !field_21fc )
		fn_00471f15();
	else
		fn_00471e9f();
	fn_00472136();
	for ( i = 0; i < sizeof( g_00848500 ) / sizeof( g_00848500[ 0 ] ); i++ )
	{
		fn_004d34c5( g_00848500[ i ], i >= field_2204 );
		fn_004d34c5( g_00848518[ i ], i >= field_2204 );
	}
	if ( !field_21fc )
	{
		gObject_0092deb4->vfunction2( 0, -1 );
		for ( i = 0; i < sizeof( g_00848530 ) / sizeof( g_00848530[ 0 ] ); i++ )
		{
			( (C_004729a6_ship *)field_1fa4_entries )[ i ].m_00 = false;
			( (C_004729a6_ship *)field_1fa4_entries )[ i ].m_04 = -1;
			( (C_004729a6_ship *)field_1fa4_entries )[ i ].m_08 = "";
			( (C_004729a6_ship *)field_1fa4_entries )[ i ].m_30 = "";
			field_978[ i ] = tString( "" );
			field_af8[ i ] = tString( "" );
			fn_004d33a8( g_00848530[ i ], 0 );
			fn_004d34c5( g_00848530[ i ], true );
			for ( int j = 0; j < 6; j++ )
				( (int ( * )[ 6 ])field_d94 )[ j ][ i ] = 0;
		}
	}
	field_c78 = tString( "" );
	field_cb8 = tString( "" );
	field_cf8 = tString( "" );
	for ( i = 0; i < 6; i++ )
	{
		fn_004d346f( g_008485f0[ i ], (const char *)field_0c );
		fn_004d346f( g_00848608[ i ], (const char *)field_0c );
	}
	if ( !field_11 )
		fn_004d3340( g_00847e78 );
	else
	{
		for ( i = 0; i < 6; i++ )
		{
			fn_004d3455( g_00848548[ i ] );
			fn_004d3455( g_00848560[ i ] );
			fn_004d3455( g_00848578[ i ] );
			fn_004d3455( g_00848590[ i ] );
		}
		fn_004d3455( 0x10005 );
		fn_004d3455( 0x10025 );
	}
	fn_0047339f();
}

// FUNCTION: STARFLEETOP 0x00471e9f
void tState_Multiplayer::fn_00471e9f()
{
	for ( int i = 0; i < 6; i++ )
	{
		fn_004d34c5( g_008484a0[ i ], true );
		if ( field_11 && i < field_2208 && !( field_2200 & 4 ) )
			fn_004d34e8( (long)g_008485a8[ i ], field_0c, 0 );
		else
			fn_004d34e8( (long)g_008485a8[ i ], field_0c, 1 );
		fn_004d34e8( (long)g_008485c0[ i ], field_0c, 1 );
		fn_004d34e8( (long)g_008485d8[ i ], field_0c, 1 );
	}
}

// HYPOTHESIS: empties the six players' values and resets their controls.
// FUNCTION: STARFLEETOP 0x00471f15
void tState_Multiplayer::fn_00471f15()
{
	for ( int i = 0; i < 6; i++ )
	{
		field_98[ i ] = tString( "" );
		fn_004d34c5( g_008484a0[ i ], true );
		fn_004d33a8( g_008484a0[ i ], 0 );
		if ( field_11 && i < field_2208 && !( field_2200 & 4 ) )
			fn_004d34e8( (long)g_008485a8[ i ], field_0c, 0 );
		else
			fn_004d34e8( (long)g_008485a8[ i ], field_0c, 1 );
		fn_004d33a8( g_008484e8[ i ], 0 );
		fn_004d34e8( (long)g_008485c0[ i ], field_0c, 1 );
		fn_004d34e8( (long)g_008485d8[ i ], field_0c, 1 );
		for ( int j = 0; j < 6; j++ )
			fn_004d33a8( g_008484b8[ j ], fn_0046f24b( j ) );
		field_218[ i ] = tString( "0" );
		( (int *)field_398 )[ i ] = 0;
		field_3b0[ i ] = tString( "" );
		field_530[ i ] = 0;
		field_8d8[ 0x18 + i ] = 0;
		if ( field_11 )
		{
			fn_004d3455( g_00848548[ i ] );
			fn_004d3455( g_00848560[ i ] );
			fn_004d3455( g_00848578[ i ] );
			fn_004d3455( g_00848590[ i ] );
		}
	}
	*(int *)&field_1f78[ 4 ] = 0;
	*(int *)&field_1f78[ 8 ] = 0;
}

}	// namespace tState_Namespace_Multiplayer
