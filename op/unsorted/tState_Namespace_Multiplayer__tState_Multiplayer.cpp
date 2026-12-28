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

// HYPOTHESIS: shows the players there are, or why there are none. Not exact: every instruction is the
// original's, but in the first two loops ebx and edi are the other way round (the node belongs in edi,
// the player's number in ebx). No change from: one node variable for both loops, separate loop counters,
// player declared earlier, outside or const, or a pointer to the first name; a local for player - 1 used
// throughout gives the registers but another frame (20%).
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
		field_8d8[ 0x18 + player - 1 ] = node->field_6E;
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
