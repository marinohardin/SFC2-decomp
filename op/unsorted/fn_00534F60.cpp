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

#include "unsorted/fn_004309ad_Object.h"
// The struct is in unsorted/fn_004309ad_Object.h.

#include "unsorted/C_004729a6.h"
#include "unsorted/fn_004321ef_owner.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/tObject_0090b730.h"

class tObject;
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );
// HYPOTHESIS: deletes every team of the vector at 0x0090b738, from the last down.
// FUNCTION: STARFLEETOP 0x00534f60
void fn_00534f60_owner::fn_00534f60()
{
	( (fn_004321ef_owner *)&gNetControl )->fn_004321ef( 0 );
	while( !fn_0060cac6_teams( gObject_0090b730.m_08 ).empty() )
	{
		delete fn_0060cac6_teams( gObject_0090b730.m_08 ).back();
		// MATCH-ONLY: the folded copies of erase are claimed under these element types.
		std::vector< void * > &teams = *(std::vector< void * > *)&gObject_0090b730.m_08;
		teams.erase( teams.end() - 1 );
	}
	std::vector< tObject * > &all = *(std::vector< tObject * > *)&gObject_0090b730.m_08;
	all.erase( all.begin(), all.end() );
}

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
