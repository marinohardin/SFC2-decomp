// FUNCTION: STARFLEETOP 0x0047301e
// HYPOTHESIS: stdcall free function (the original returns with ret 4)
int __stdcall FUN_0047301e(int param_1)
{
	int result;

	switch (param_1) {
	case 0x10052:
		result = 4;
		break;
	case 0x10053:
		result = 3;
		break;
	case 0x10054:
		result = 2;
		break;
	case 0x10055:
		result = 0;
		break;
	default:
		result = -1;
		break;
	}
	return result;
}

#include "unsorted/tState_Multiplayer.h"

#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tNetControl.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_0043249c_owner.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/tNetMsg_kPlayerInfo.h"
#include "unsorted/tNetMsg_kRejectPlayer.h"
#include "unsorted/tNetMsg_kSetPlayerReady.h"
#include "unsorted/tNetMsg_kSetPlayerTag.h"
#include "unsorted/tNetMsg_kSetPlayerTeam.h"
#include "unsorted/tNetMsg_kSetPlayerBPVLimit.h"
#include "unsorted/C_004729a6.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00424d28_class.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/tSetupScript.h"

class tEntityMgr;
extern tEntityMgr g_008e1060;
long __fastcall fn_005e8efa( void* self );

using namespace tState_Namespace_Multiplayer;

extern const char *g_00847e78;	// HYPOTHESIS: the name of the "HostSettings" control group
void fn_004d3340( const char *pszName );

char *__stdcall fn_00473194( tState_Multiplayer *param_1 );

long fn_004d33a8( long arg1, long arg2 );

extern fn_0040a621_List g_008949a0;
class tStrMgrCore;
extern tStrMgrCore g_008f5118;
long __fastcall fn_005c7fb3( char* param_1 );

// HYPOTHESIS: true when the ship type of this name exists and its level is one the game allows.
// FUNCTION: STARFLEETOP 0x00473049
char tState_Multiplayer::fn_00473049( void *entry )
{
	bool allowed = false;
	tShipSpecs specs;
	bool found = g_008949a0.dc_FindShipSpecs( (const char *)entry, &specs );
	if ( found )
	{
		long level = specs.m_5e0;
		if ( level <= fn_005c7fb3( (char *)&gObject_0090b730 ) )
			allowed = true;
	}
	return allowed;
}

// HYPOTHESIS: the ready buttons are the controls from 0x10008 on.
// FUNCTION: STARFLEETOP 0x004730ba
void tState_Multiplayer::fn_004730ba( int param_1, unsigned char param_2 )
{
	fn_004d33a8( param_1 + 0x10008, param_2 );
	if ( param_1 == *(int *)&field_1f78[ 8 ] )
		g_0090bf18.fn_0045b76b( param_2 );
	else
	{
		char *entry = 0;
		fn_00472e88( &entry, param_1 );
		if ( entry )
			entry[ 0x28 ] = param_2;
		tNetMsg_kSetPlayerReady msg( ( (long *)&field_14[ 0xc ] )[ param_1 ], param_2 );
		gNetControl.mQueueMsg( &msg, 0x29, -1, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x00473141
int __stdcall FUN_00473141( tState_Multiplayer *param_1 )
{
	int count = 0;
	char *p = fn_00473194( param_1 );
	unsigned int i;
	char *q;
	for ( i = 0, q = p; i < 6; i++, q += 0x5c )
	{
		if ( p == 0 )
			break;
		if ( *q != 0 )
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x0047316a
int tState_Multiplayer::FUN_0047316a( tState_Multiplayer *param_1 )
{
	int count = 0;
	char *p = fn_00473194( param_1 );
	unsigned int i;
	int *q;
	for ( i = 0, q = (int *)( p + 4 ); i < 6; i++, q += 0x17 )
	{
		if ( p == 0 )
			break;
		if ( *q != -1 )
			count++;
	}
	return count;
}

// HYPOTHESIS: gathers the ships' names already in use, this player's and every team's, in the
// list of strings at 0x008f5118.
// FUNCTION: STARFLEETOP 0x004731cb
void tState_Multiplayer::fn_004731cb()
{
	fn_00424d28_class &names = *reinterpret_cast<fn_00424d28_class *>( &g_008f5118 );
	names.fn_00424d28();
	C_004729a6_ship *ships = (C_004729a6_ship *)field_1fa4_entries;
	int i;
	for ( i = 0; i < 6; i++ )
	{
		if ( ships[i].m_30.mStrLen() > 0 )
			names.fn_00424d37( ships[i].m_30 );
	}
	std::vector<C_004729a6 *> &teams = fn_0060cac6_teams( gObject_0090b730.m_08 );
	for ( unsigned int team = 0; team < teams.size(); team++ )
	{
		C_004729a6 *entry = teams[team];
		for ( i = 0; i < 6; i++ )
		{
			if ( entry->m_40[i].m_30.mStrLen() > 0 )
				names.fn_00424d37( entry->m_40[i].m_30 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00473243
void tState_Multiplayer::fn_00473243( int param_1, int param_2 )
{
	long player = ( (long *)&field_14[ 0xc ] )[ param_1 ];
	if ( player && field_11 )
	{
		tNetMsg_kSetPlayerBPVLimit msg;
		msg.field_0x4 = player;
		msg.field_0x8 = param_2;
		gNetControl.mQueueMsg( &msg, 0x36, -1, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x0047328b
void tState_Multiplayer::fn_0047328b()
{
	gObject_0090b730.fn_0060ca42( 2 );
	field_1f78[0] = 0;
	fn_004d3340( g_00847e78 );
	fn_00472356();
	int count = gObject_0092deb4->vfunction9();
	for ( int i = 0; i < count; i++ )
	{
		gObject_0092deb4->vfunction10( fn_005e8efa( &g_008e1060 ) + i, i, 1 );
	}
	( (tSetupScript &)g_00c2f468 ).fn_00534fc1( 0, true, 5 );
}

long fn_004d338b( long arg1 );
void fn_004d34c5( int id, bool enable );

// HYPOTHESIS: the texts of two reasons for turning a player away.
extern const char *g_00847e88;
extern const char *g_00847e94;

// FUNCTION: STARFLEETOP 0x00473302
void tState_Multiplayer::fn_00473302( int param_1 )
{
	gNetControl.fn_0043386b( param_1 );
	tNetMsg_kRejectPlayer msg;
	if ( gNetControl.fn_004326a4() != 2 && gNetControl.fn_004326a4() != 1 )
		msg.fField4 = g_00847e88;
	else
		msg.fField4 = g_00847e94;
	gNetControl.mQueueMsg( &msg, 0x32, param_1, -1, -1.0 );
}

// FUNCTION: STARFLEETOP 0x0047339f
void tState_Multiplayer::fn_0047339f()
{
	tState_Multiplayer *p;
	if ( fn_004d338b( 0x1003d ) == 0 )
		p = *(tState_Multiplayer **)&field_1f78[ 8 ];
	else
		p = *(tState_Multiplayer **)&field_1f78[ 0xc ];
	bool enable;
	if ( FUN_0047316a( p ) == 0 )
		enable = true;
	else
		enable = ( ~(unsigned char)field_2200 & 1 ) != 0;
	fn_004d34c5( 0x10062, enable );
}

// HYPOTHESIS: control numbers, two for each of the six players.
extern long g_008484a0[ 6 ];
extern long g_008484b8[ 6 ];

long __stdcall FUN_00473792( long param_1 );

// MATCH-ONLY: 0x00473792 ignores the object 0x004733f4 loads into ecx for it, as it does the one
// 0x004725e5 loads.
typedef long ( tState_Multiplayer::*fn_004733f4_method )( long );
inline fn_004733f4_method fn_004733f4_member( long ( __stdcall *function )( long ) )
{
	union
	{
		long ( __stdcall *function )( long );
		fn_004733f4_method member;
	} cast;
	cast.function = function;
	return cast.member;
}

// HYPOTHESIS: sends what is known of this machine's own player.
// FUNCTION: STARFLEETOP 0x004733f4
void tState_Multiplayer::fn_004733f4( int param_1 )
{
	int ships = FUN_00473141( *(tState_Multiplayer **)&field_1f78[ 8 ] );
	tNetMsg_kPlayerInfo msg;
	msg.fField4 = ( (int *)&field_14[ 0xc ] )[ *(int *)&field_1f78[ 8 ] ];
	msg.fField8 = *(int *)&field_1f78[ 8 ];
	msg.fFieldC = ( this->*fn_004733f4_member( FUN_00473792 ) )( g_008484b8[ *(int *)&field_1f78[ 8 ] ] );
	msg.fField10 = ( (int *)&field_14[ 0x24 ] )[ *(int *)&field_1f78[ 8 ] ];
	msg.fField14 = ships;
	msg.fField18 = ( (int *)field_398 )[ *(int *)&field_1f78[ 8 ] ];
	msg.fField1C = (unsigned char)fn_004d338b( g_008484a0[ *(int *)&field_1f78[ 8 ] ] );
	msg.fField20 = field_3b0[ *(int *)&field_1f78[ 8 ] ].m18.mGetInt32s();
	msg.fField24 = ( (int *)&field_14[ 0x3c ] )[ *(int *)&field_1f78[ 8 ] ];
	msg.fField28 = ( (int *)&field_14[ 0x54 ] )[ *(int *)&field_1f78[ 8 ] ];
	msg.fField2C = ( (int *)&field_14[ 0x6c ] )[ *(int *)&field_1f78[ 8 ] ];
	msg.fField30 = field_8d8[ 0x18 + *(int *)&field_1f78[ 8 ] ];
	msg.fField34 = 0;
	gNetControl.mQueueMsg( &msg, 0x2f, param_1, -1, -1.0 );
}

extern double g_00c7c148;	// the current time
void fn_004be461();
void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004cbdae( const char *spec, int index, const char *name, const tString &value, tString &result );

// FUNCTION: STARFLEETOP 0x004734c7
bool tState_Multiplayer::fn_004734c7()
{
	long player;
	int event;
	while ( ( event = gNetControl.fn_00431e04( &player ) ) != 0 )
	{
		switch ( event )
		{
		case 3:
		{
			char index = player - 1;
			fn_00471f15();
			fn_00470e13();
			fn_00472161();
			fn_00472356();
			gNetControl.fn_00433685( player );
			tNetMsg_kSetPlayerTeam team;
			team.field_0x4 = player;
			team.field_0x8 = FUN_0047378b( index );
			gNetControl.mQueueMsg( &team, 0x2b, -1, -1.0 );
			tNetMsg_kSetPlayerTag tag;
			tag.field_0x4 = player;
			tag.field_0x8 = index;
			gNetControl.mQueueMsg( &tag, 0x2c, -1, -1.0 );
			break;
		}
		case 2:
		{
			field_1f78[ 0 ] = 1;
			c_0043127f_node *node = gNetControl.fn_004314f5( player );
			if ( node )
			{
				const char *name = node->field_4;
				tString text;
				if ( name )
					fn_004cbdae( "JoinStatus", 4, "playerName", name, text );
				else
					fn_004cbd87( "JoinStatus", 4, text );
				fn_004be461();
				field_938 = text;
			}
			if ( ( (fn_0043249c_owner *)&gNetControl )->fn_0043249c( player ) )
			{
				field_1f98 = g_00c7c148 + 2000000.0;
				return false;
			}
			if ( player == gNetControl.fn_00431c79() )
			{
				field_1f98 = g_00c7c148;
				return false;
			}
			fn_00471f15();
			break;
		}
		case 1:
		{
			char index = player - 1;
			gNetControl.fn_00433685( player );
			tNetMsg_kSetPlayerTeam team;
			team.field_0x4 = player;
			team.field_0x8 = FUN_0047378b( index );
			gNetControl.mQueueMsg( &team, 0x2b, -1, -1.0 );
			tNetMsg_kSetPlayerTag tag;
			tag.field_0x4 = player;
			tag.field_0x8 = index;
			gNetControl.mQueueMsg( &tag, 0x2c, -1, -1.0 );
			break;
		}
		}
	}
	while ( ( event = gNetControl.fn_00431e6e() ) != 0 )
	{
		if ( event == 5 )
		{
			tString text;
			fn_004cbd87( "ModemStatus", 5, text );
			fn_004be461();
			field_938 = text;
			field_1f98 = g_00c7c148;
			return false;
		}
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x0047378b
int tState_Multiplayer::FUN_0047378b( int param_1 )
{
	return param_1;
}

// FUNCTION: STARFLEETOP 0x00473792
long __stdcall FUN_00473792( long param_1 )
{
	if ( param_1 < 0x1000e || param_1 > 0x10013 )
		return -1;
	return fn_004d338b( param_1 );
}

// FUNCTION: STARFLEETOP 0x00473c2a
// FUNCTION: STARFLEETOP 0x00473c1e
// FUNCTION: STARFLEETOP 0x004737bd
tState_Namespace_Multiplayer::tState_Multiplayer g_tState_Multiplayer;

// MATCH-ONLY: both constructors are inline in the original; unsorted/tValueBase.h declares them out
// of line for other units' sake. Only with both inline here does VC6 call tValueI<tString>'s
// constructor (0x0043d2ef) for the state's first two single values and expand it for the others.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

void* __fastcall fn_004309ad( void* object );

inline fn_004737c7_pad::fn_004737c7_pad()
{
	fn_004309ad( this + 1 );
}

namespace tState_Namespace_Multiplayer
{

// FUNCTION: STARFLEETOP 0x004737c7
tState_Multiplayer::tState_Multiplayer()
	: field_21fc( 0 )
{
	// MATCH-ONLY: leaves no code. VC6's inline budget grows with the size of the function; with this
	// it expands tValueI<tString>'s constructor from field_c78 on, as in the original. What the
	// original has here is not recovered.
	int unused = field_2200 + field_2204 * field_2208 + field_220c;
}

}	// namespace tState_Namespace_Multiplayer

// The deleting destructor, which VC6 emits with the class's vftable.
// FUNCTION: STARFLEETOP 0x004739e8 ??_GtState_Multiplayer@tState_Namespace_Multiplayer@@UAEPAXI@Z

// The destructor is the compiler's own; the global above makes VC6 emit it.
// FUNCTION: STARFLEETOP 0x00473a04 ??1tState_Multiplayer@tState_Namespace_Multiplayer@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00473c34
void* __stdcall FUN_00473c34()
{
	return &g_tState_Multiplayer;
}

// The implicit constructor; the function below makes this unit emit it.
// FUNCTION: STARFLEETOP 0x00473c3a ??0?$tValue@J@@QAE@XZ

// MATCH-ONLY: never called; makes this unit emit the constructor above; not a function of the
// original.
#pragma inline_depth( 0 )
tValue<long> *fn_emit_00473c3a()
{
	return new tValue<long>;
}
#pragma inline_depth()
