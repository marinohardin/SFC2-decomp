// Unit:      unsorted/fn_00433000.cpp
// Functions: 0x0043301a to 0x00433685, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>
#include "Common/Thread/Optex.h"
#include "unsorted/tNetControl.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/tNetMsg_kPlayerInfo.h"
#include "unsorted/tNetMsg_kRejectPlayer.h"

extern int g_008f5b84;	// HYPOTHESIS: the local player's id
extern tOptex g_008fe8d8;
extern bool g_008f5b89;	// HYPOTHESIS: set when a player's node changes; fn_00432470 clears it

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
