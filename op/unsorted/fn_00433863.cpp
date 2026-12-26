// Unit:      unsorted/fn_00433863.cpp
// Functions: 0x00433863 to 0x004338f8, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>
#include "unsorted/tNetControl.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/tNetMsg_kSessionChat.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_00571a58_owner.h"

extern int g_008f5b84;	// HYPOTHESIS: the local player's id

// HYPOTHESIS: the six bytes an entry of tNetControl's list at field_8CF0 holds, by the two
// stores of its constructor; fn_00433685 compares the first four with a player's address.
class c_004338d7
{
public:
	c_004338d7();

	char m_0[4];
	char m_4[2];
};

#include "unsorted/fn_00433863_owner.h"

// FUNCTION: STARFLEETOP 0x00433863
void fn_00433863_owner::fn_00433863()
{
	m_string.tString::~tString();
}

// FUNCTION: STARFLEETOP 0x0043386b
void tNetControl::fn_0043386b( int aPlayer )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	c_004338d7 *address = new c_004338d7;
	memcpy( address, player->field_95, 4 );
	((fn_00571a58_owner *)&field_8CF0)->fn_00571a69( (int)&address );
}

// FUNCTION: STARFLEETOP 0x004338d7
c_004338d7::c_004338d7()
{
	memset( m_0, 0, 4 );
	memset( m_4, 0, 2 );
}

// HYPOTHESIS: 0x30 is the command kSessionChat; field_74 is the player's team and field_4 the name.
// FUNCTION: STARFLEETOP 0x004338f8
void tNetControl::fn_004338f8( tString &aText, bool aTeamOnly, char aKind )
{
	if( !field_8CB8 )
	{
		fn_00431551();
		if( !field_8CB8 )
			return;
	}

	c_0043127f_node *self = fn_004314f5( g_008f5b84 );
	if( !self )
		return;

	int team = self->field_74;

	tNetMsg_kSessionChat msg;
	msg.fField4 = g_008f5b84;
	msg.fField8 = aKind;
	msg.fField34 = gObject_0092deb4->vfunction67();

	tString name;
	if( aText[0] == '/' )
	{
		int space = aText.find( ' ' );
		name = aText.substr( 1, space - 1 );
		tString text = aText.substr( space + 1 );
		if( text.mStrLen() < 1 )
			return;
		msg.fFieldC = text;

		int length = name.mStrLen();
		char *str = name.mCharStr();
		if( length )
		{
			if( stricmp( str, "team" ) == 0 )
			{
				aTeamOnly = true;
				name = "";
			}
			else if( length == 1 )
			{
				if( *str >= 'A' && *str <= 'F' )
				{
					team = *str - 'A';
					aTeamOnly = true;
					name = "";
				}
				else if( *str >= 'a' && *str <= 'f' )
				{
					team = *str - 'a';
					aTeamOnly = true;
					name = "";
				}
			}
			else
				mQueueMsg( &msg, 0x30, g_008f5b84, -1, -1.0 );
		}
	}
	else
		msg.fFieldC = aText;

	c_0043127f_node *node = (c_0043127f_node *)field_8CB8;
	while( node )
	{
		if( name.mStrLen() == 0 )
		{
			if( node->field_94 && ( !aTeamOnly || node->field_74 == team ) )
			{
				int player = node->field_68;
				mQueueMsg( &msg, 0x30, player, -1, -1.0 );
			}
		}
		else if( stricmp( name.mCharStr(), node->field_4 ) == 0 )
		{
			if( node->field_68 != g_008f5b84 )
			{
				int player = node->field_68;
				mQueueMsg( &msg, 0x30, player, -1, -1.0 );
				return;
			}
		}
		node = node->next;
	}
}
