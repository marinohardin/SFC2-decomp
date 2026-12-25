#include "unsorted/tState_Tactical.h"
#include "unsorted/tNetMsg_kChangeHost.h"
#include "unsorted/tNetControl.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tEntity.h"
#include "unsorted/tObject_0096ed60.h"

using namespace tState_Namespace_Tactical;

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
extern const char *g_00850bc4;
// HYPOTHESIS: four colour bytes (00 ff ff ff, yellow), passed by address as the text's colour.
extern const unsigned char g_007a12dc[4];

void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004cbdae( const char *spec, int index, const char *name, const tString &value, tString &result );
// HYPOTHESIS: a free function: it never reads ecx.
void fn_004ad78d();
long fn_004d33a8( long arg1, long arg2 );

// HYPOTHESIS: shows the text of a closed session and queues command 0x12 to this player.
// FUNCTION: STARFLEETOP 0x004ad78d
void fn_004ad78d()
{
	tString text;
	fn_004cbd87( "CloseSession", 0, text );
	g_0096908c->vfunction7( text.mCharStr(), (long)g_007a12dc );
	gNetControl.mQueueMsg( 0, 0x12, gNetControl.fn_00431c79(), -1, 0.0 );
}

// HYPOTHESIS: a member of the tactical state, which alone here has a member at +0x4ac. It keeps
// the value, hands it to 0x004d33a8 and reports it for the player's ship.
// FUNCTION: STARFLEETOP 0x004ad814
void tState_Tactical::fn_004ad814( int param_1 )
{
	field_4ac = param_1;
	fn_004d33a8( 0x1009b, param_1 );
	tEntity *entity = g_008e1060.mGetPlayersControledEntity();
	if ( entity )
		gObject_0096ed60.fn_0052c6cf( entity->fTeam, entity->fID, 0x200, param_1, 0, 0, 0, 0,
			0.0f, 0.0f, 0.0f, 0.0f, 0.0f );
}

// HYPOTHESIS: returns the rectangle at +0x25c when it is non-empty and field_274 is not negative.
// FUNCTION: STARFLEETOP 0x004ad878
int *tState_Tactical::fn_004ad878()
{
	int *rect = field_25c;
	if ( rect[0] >= rect[2] || rect[1] >= rect[3] || field_274 < 0 )
		return 0;
	return rect;
}

// HYPOTHESIS: returns the rectangle at +0x278 when it is non-empty and field_290 is not negative.
// FUNCTION: STARFLEETOP 0x004ad89d
int *tState_Tactical::fn_004ad89d()
{
	int *rect = field_278;
	if ( rect[0] >= rect[2] || rect[1] >= rect[3] || field_290 < 0 )
		return 0;
	return rect;
}

// HYPOTHESIS: the owner is the tactical state, which holds the functions around it. Event 2 is a
// player who left and 0x37 is the command kChangeHost.
// FUNCTION: STARFLEETOP 0x004ada57
void tState_Tactical::fn_004ada57()
{
	int event;

	if( gNetControl.fn_00432470() )
	{
		long player;

		while( ( event = gNetControl.fn_00431e04( &player ) ) != 0 )
		{
			switch( event )
			{
			case 2:
				c_0043127f_node *node = gNetControl.fn_004314f5( player );
				if( node && node->field_94 )
				{
					tString text;
					fn_004cbdae( "JoinStatus", 4, "playerName", node->field_4, text );
					g_0096908c->vfunction8( text.mWideStr(), 0 );
				}
				for( tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev )
				{
					if( player == g_008e1060.fn_0042370f( entity->fID ) && ( entity->fClassification & 2 ) && entity->fBelongsToHumanFleet )
						entity->vfunction5();
				}
				break;
			}
		}
	}

	while( ( event = gNetControl.fn_00431e3c() ) != 0 )
	{
		if( event == 3 )
		{
			tNetMsg_kChangeHost msg;
			msg.field_0x4 = gNetControl.fn_004324ab();
			msg.field_0x8 = gNetControl.fn_00431c79();
			msg.field_0xc = gNetControl.fn_004314f5( msg.field_0x4 )->field_70;
			gNetControl.mQueueMsg( &msg, 0x37, -1, -1.0 );
		}
	}

	while( ( event = gNetControl.fn_00431e6e() ) != 0 )
	{
		if( event == 5 )
		{
			tString text;
			fn_004cbd87( "ModemStatus", 5, text );
			g_0096908c->vfunction8( text.mWideStr(), (long)g_007a12dc );
			field_468 = g_00850bc4;
			fn_004ad78d();
		}
	}
}

// HYPOTHESIS: the one camera manager; its name is not known.
// FUNCTION: STARFLEETOP 0x004add2b
// FUNCTION: STARFLEETOP 0x004add21
tCameraMgrEx g_00918890;

// FUNCTION: STARFLEETOP 0x004add41
tCameraMgrEx::~tCameraMgrEx()
{
}
