// Unit:      unsorted/fn_00534F60.cpp
// Functions: 0x00534f60 to 0x00534fc1 (op/UNITS.tsv); original file unknown.

#include "Tiger/tstring.h"
#include "unsorted/tNetMsg_kCueRecording.h"
#include "unsorted/tNetControl.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tSetupScript.h"

void fn_007364c0( char *aDest, const char *aSource );
void fn_0060c3fa();
void fn_0060c41e();
// HYPOTHESIS: gives the name of the script with the index.
const char *fn_0060e0cf( short aIndex );
// HYPOTHESIS: finds a script of the kind by its name; the result is taken as a string.
const char *fn_0060e173( const tString &aName, int aKind );
// HYPOTHESIS: the argument is the address of a tString, as 0x0060de73 passes it.
void fn_0060de93( char *aRecord );
void *fn_0060df6e();
C_0060e11e *fn_0060e11e();

// HYPOTHESIS: the ten bytes 0x004309ad initializes, by the widths of its stores; 0x00432cea's
// record holds one at +0xe0. The first member is the index of the session's script.
struct fn_004309ad_Object
{
	short m_0;
	char m_2;
	char m_3;
	char m_4;
	short m_6;
	char m_8;
	char m_9;
};

// FUNCTION: STARFLEETOP 0x00534fc1
int tSetupScript::fn_00534fc1( const char *aName, bool aRefresh, int aKind )
{
	char name[256];

	fn_0060c3fa();
	fn_0060c41e();
	gNetControl.fn_00433d8a();

	int state = gNetControl.fn_004317bd();
	if( state == 0 )
	{
		gNetControl.fn_00431917();
		state = gNetControl.fn_004317bd();
	}
	if( state == 1 )
	{
		gNetControl.fn_004325a9( 8 );
		state = gNetControl.fn_004317bd();
	}
	if( state & 2 )
	{
		gNetControl.fn_004319c0();
		// The object is the tEntityMgr; the byte at +0x14 is its protected fHost.
		((tEntityMgr &) gObject_008e1060).mSetPlayerNumber( gNetControl.fn_00431c79() );
		gObject_008e1060.fField00[0x14] = 1;
	}

	char *session = gNetControl.fn_00432cea();
	if( session )
	{
		fn_004309ad_Object &settings = *(fn_004309ad_Object *)m_2a54;
		settings = *(fn_004309ad_Object *)( session + 0xe0 );
		if( aRefresh )
			gNetControl.fn_00433d8a();

		tNetMsg_kCueRecording msg;

		if( !aName )
		{
			fn_007364c0( name, fn_0060e0cf( settings.m_0 ) );
			msg.fField8 = name;
		}
		else
		{
			fn_007364c0( name, aName );
			const char *script = fn_0060e173( tString( name ), aKind );
			if( !script && aKind == 4 )
			{
				script = fn_0060e173( tString( name ), 9 );
				aKind = 9;
			}
			msg.fField4 = aKind;
			fn_0060de93( (char *)&tString( script ) );
			fn_0060df6e();
			msg.fField8 = name;
		}
		gNetControl.mQueueMsg( &msg, 0x6c, -1, -1.0 );

		if( !name[0] || !fn_0060e11e() )
			return -1;

		g_0090bf18.fn_0045b82f( name );
		return 0;
	}
	return -1;
}
