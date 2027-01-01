// Unit:      unsorted/fn_00433000.cpp
// Functions: 0x0043301a to 0x00433685, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the switch declares fn_004331ba.
#define TNETCONTROL_FN_004342EB
#include <string.h>
#include "Common/Thread/Optex.h"
#include "Tiger/tstringtag.h"
#include "unsorted/tNetControl.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_0042d5ff_owner.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/tNetMsg_kPlayerInfo.h"
#include "unsorted/tNetMsg_kRejectPlayer.h"
#include "unsorted/tObject_0096ed60.h"

extern int g_008f5b84;	// HYPOTHESIS: the local player's id
extern tOptex g_008fe8d8;
extern bool g_008f5b89;	// HYPOTHESIS: set when a player's node changes; fn_00432470 clears it
extern fn_0040a621_List g_008949a0;
extern fn_0042d5ff_owner g_008f5340;

// FUNCTION: STARFLEETOP 0x0043301a
bool tNetControl::fn_0043301a()
{
	bool result = true;
	for( c_0043127f_node *node = (c_0043127f_node *)field_8CB8; node; node = node->next )
	{
		if( !node->field_6C )
			result = false;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00433033
void tNetControl::fn_00433033( int aPlayer, int aValue )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	player->field_70 = aValue;
	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}

// FUNCTION: STARFLEETOP 0x0043307e
void tNetControl::fn_0043307e( int aPlayer, int aValue )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	player->field_74 = aValue;
	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}

// FUNCTION: STARFLEETOP 0x004330c9
void tNetControl::fn_004330c9( int aPlayer, int aValue )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	player->field_7C = aValue;
	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}

// FUNCTION: STARFLEETOP 0x00433114
void tNetControl::fn_00433114( int aPlayer, int aValue1, int aValue2 )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	player->field_80 = aValue1;
	player->field_84 = aValue2;
	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}

// FUNCTION: STARFLEETOP 0x0043316c
void tNetControl::fn_0043316c( int aPlayer, int aValue )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	player->field_90 = aValue;
	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}

// MATCH-ONLY: reads the flag through an inline function, as a getter of the node's class would; a
// direct read of the field gives 0x004331ba another register allocation.
inline unsigned char fn_004331ba_flag( c_0043127f_node *node )
{
	return node->field_94;
}

// HYPOTHESIS: stores three values a player sent; when the flag is set, each one that differs from
// this machine's own is reported in the chat. The third is the checksum of the model size file.
// FUNCTION: STARFLEETOP 0x004331ba
void tNetControl::fn_004331ba( int aPlayer, int aValue1, int aValue2, int aValue3, char aValue4 )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	player->field_9C = aValue1;
	player->field_A0 = aValue2;
	player->field_A4 = aValue3;
	if( aValue4 )
	{
		if( player->field_9C != ((fn_005e89fd_layout *)&g_008949a0)->fn_005e8f25() )
		{
			c_0043127f_node *sender = gNetControl.fn_004314f5( aPlayer );
			if( sender && fn_004331ba_flag( sender ) )
			{
				tString text( sender->field_4 );
				tString before( "" );
				tString after( "" );
				tStringGroupTag *tag = new tStringGroupTag( "HUDText" );
				if( tag )
				{
					after = tag->mGetString( 8 );
					before = tag->mGetString( 9 );
					delete tag;
				}
				int localPlayer = gNetControl.fn_00431c79();
				c_0043127f_node *self = gNetControl.fn_004314f5( localPlayer );
				if( fn_004331ba_flag( self ) )
				{
					tString name( self->field_4 );
					text = text + before + name + after;
					fn_004338f8( text, false, 1 );
				}
			}
		}

		if( player->field_A0 != gObject_0096ed60.fn_0052c39f() )
		{
			c_0043127f_node *sender = gNetControl.fn_004314f5( aPlayer );
			if( sender && fn_004331ba_flag( sender ) )
			{
				tString text( sender->field_4 );
				tString before( "" );
				tString after( "" );
				tStringGroupTag *tag = new tStringGroupTag( "HUDText" );
				if( tag )
				{
					after = tag->mGetString( 8 );
					before = tag->mGetString( 11 );
					delete tag;
				}
				int localPlayer = gNetControl.fn_00431c79();
				c_0043127f_node *self = gNetControl.fn_004314f5( localPlayer );
				if( fn_004331ba_flag( self ) )
				{
					tString name( self->field_4 );
					text = text + before + name + after;
					fn_004338f8( text, false, 1 );
				}
			}
		}

		if( player->field_A4 != g_008f5340.fn_0042d5ff() )
		{
			c_0043127f_node *sender = gNetControl.fn_004314f5( aPlayer );
			if( sender && fn_004331ba_flag( sender ) )
			{
				tString text( sender->field_4 );
				tString before( "'s model size data differs from " );
				tString after( "'s" );
				int localPlayer = gNetControl.fn_00431c79();
				c_0043127f_node *self = gNetControl.fn_004314f5( localPlayer );
				if( fn_004331ba_flag( self ) )
				{
					tString name( self->field_4 );
					text = text + before + name + after;
					fn_004338f8( text, false, 1 );
				}
			}
		}
	}

	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}

// FUNCTION: STARFLEETOP 0x0043363a
void tNetControl::fn_0043363a( int aPlayer, unsigned char aValue )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	player->field_6E = aValue;
	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}

// MATCH-ONLY: the library vector of pointers that field_8CF0 stands for (its destructor is the
// folded 0x00571a7a); its size, begin and end are used.
inline std::vector< void * > &fn_00433685_addresses( fn_005717f7_vector &v )
{
	return *(std::vector< void * > *)&v;
}

// HYPOTHESIS: 0x32 and 0x2f are the commands kRejectPlayer and kPlayerInfo. field_95 starts with
// the four bytes compared with each entry of field_8CF0.
// FUNCTION: STARFLEETOP 0x00433685
void tNetControl::fn_00433685( int aPlayer )
{
	if( !fn_004317c3() )
		return;

	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	if( fn_00433685_addresses( field_8CF0 ).size() )
	{
		for( std::vector< void * >::iterator it = fn_00433685_addresses( field_8CF0 ).begin();
			it != fn_00433685_addresses( field_8CF0 ).end(); it++ )
		{
			void *address = *it;
			if( memcmp( address, player->field_95, 4 ) == 0 )
			{
				tNetMsg_kRejectPlayer msg;
				if( fn_004326a4() != 2 && fn_004326a4() != 1 )
					msg.fField4 = "GameConnections";
				else
					msg.fField4 = "GameBrowser";
				mQueueMsg( &msg, 0x32, aPlayer, -1, -1.0 );
			}
		}
	}

	if( aPlayer != g_008f5b84 && player->field_94 )
	{
		for( c_0043127f_node *node = (c_0043127f_node *)field_8CB8; node; node = node->next )
		{
			if( node->field_68 != aPlayer )
			{
				tNetMsg_kPlayerInfo msg;
				msg.fField4 = node->field_68;
				msg.fField8 = node->field_70;
				msg.fFieldC = node->field_74;
				msg.fField10 = node->field_7C;
				msg.fField1C = node->field_6C;
				msg.fField14 = node->field_80;
				msg.fField18 = node->field_84;
				msg.fField20 = node->field_90;
				msg.fField24 = node->field_9C;
				msg.fField28 = node->field_A0;
				msg.fField2C = node->field_A4;
				msg.fField30 = node->field_6E;
				msg.fField34 = 0;
				mQueueMsg( &msg, 0x2f, aPlayer, -1, -1.0 );
			}
		}
	}
}
