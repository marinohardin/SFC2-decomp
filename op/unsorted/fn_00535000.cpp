// Unit:      unsorted/fn_00535000.cpp
// Functions: 0x005351c1 to 0x005354fe, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// MATCH-ONLY: this unit defines g_00c2f468, below, as a tSetupScript.
#define FN_00534F60_OWNER_NO_GLOBAL 1
#include "Tiger/tstring.h"
#include "unsorted/tSetupScript.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/C_004729a6.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_004321ef_owner.h"
#include "unsorted/fn_004321f9_owner.h"
#include "unsorted/fn_00571a58_owner.h"
#include "Tiger/tstringtag.h"

extern "C" int atexit(void (*func)(void));

void fn_0060d7c6();

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0053550a is not defined in a unit yet.
void fn_0053550a();

// FUNCTION: STARFLEETOP 0x005351c1
void tSetupScript::fn_005351c1( bool a1 )
{
	fn_005351f5( &m_4 );
	*( (char *)&m_4 + 0x3b8 ) = a1;
	*(int *)( (char *)&m_4 + 0x224 ) = m_2a54.m_2;
	gObject_0096ed60.fn_0052c03b( &m_4 );
}

// HYPOTHESIS: gives a record its default values.
// FUNCTION: STARFLEETOP 0x005351f5
void tSetupScript::fn_005351f5( fn_0052b2d1_Member *aMember )
{
	aMember->m_3bc = 0;
	aMember->m_20 = 0xb0;
	for( int i = 0; i < 26; i++ )
	{
		aMember->m_94[i] = -1;
		aMember->m_2c[i] = -1;
	}
	aMember->m_3b8 = false;
	aMember->m_14 = 1;
	aMember->m_18 = 0xb0;
	aMember->m_10 = -1;
	aMember->m_0 = "Default Name";
	aMember->m_1508 = "Default Title";
	aMember->m_1c = 0;
	aMember->m_1f4 = 0;
	aMember->m_10c = 0;
	aMember->m_28 = -1;
	aMember->m_224 = 0;
	aMember->m_fc = -1;
	aMember->m_100 = -1;
	aMember->m_108 = 0;
	aMember->m_104 = -1;
	aMember->m_3c0[0] = 0;
	aMember->m_1f8[0] = 0;
	aMember->m_151c = 0;
	aMember->m_14e4 = -1;
	aMember->m_14e8 = -1;
}

// FUNCTION: STARFLEETOP 0x005352b7
void fn_00534f60_owner::fn_005352b7( bool a, bool b )
{
	fn_0060d7c6();
	if( !a )
		( (tSetupScript *)this )->fn_005351c1( b );
}

// FUNCTION: STARFLEETOP 0x005352d5
void tSetupScript::fn_005352d5( tString aName, int aIndex, int a3 )
{
	m_2a60 = aIndex;
	m_2a64 = a3;
	gObject_0092deb4->vfunction32( aIndex );
	gObject_0092deb4->vfunction38( a3 );
	gObject_0092deb4->vfunction4( aName );
}

// FUNCTION: STARFLEETOP 0x0053533e
void tSetupScript::fn_0053533e( const char *aName, int aIndex, int a3, int a4, unsigned long aID )
{
	gObject_0092deb4->vfunction3( aName, a4, aIndex, a3, aID );
}

// HYPOTHESIS: enters a ship in the description of the team with the number a1. a4 is a string's
// address: every caller passes 0.
// FUNCTION: STARFLEETOP 0x0053535f
void tSetupScript::fn_0053535f( int a1, const char *aName, int aIndex, int a4, int a5, unsigned long aID )
{
	assert( aIndex < 10 );
	std::vector< C_004729a6 * > &teams = fn_0060cac6_teams( gObject_0090b730.m_08 );
	for( unsigned int i = 0; i < teams.size(); i++ )
	{
		C_004729a6 *team = teams[i];
		if( team->m_2c == a1 )
		{
			team->m_40[aIndex].m_00 = true;
			team->m_40[aIndex].m_04 = a5;
			team->m_40[aIndex].m_08 = aName;
			team->m_40[aIndex].m_30 = (const char *)a4;
			team->m_40[aIndex].m_58 = aID;
		}
	}
}

// HYPOTHESIS: adds the description of a computer player's team, under the first of the five
// names that no team has yet.
// FUNCTION: STARFLEETOP 0x005353e7
void tSetupScript::fn_005353e7( int aIndex, int a2, int a3 )
{
	tStringGroupTag tag( "AIPlayers" );
	tString name;
	std::vector< C_004729a6 * > &teams = fn_0060cac6_teams( gObject_0090b730.m_08 );
	for( int i = 0; i < 5; i++ )
	{
		name = tag.mGetString( i );
		for( std::vector< C_004729a6 * >::iterator it = teams.begin(); it != teams.end(); ++it )
		{
			C_004729a6 *other = *it;
			if( other->m_00 == name )
				goto taken;
		}
		break;
taken:	;
	}
	C_004729a6 *team = new C_004729a6;
	team->m_00 = name;
	team->m_28[0] = 0;
	team->m_2c = aIndex;
	team->m_34 = 0;
	team->m_30 = a2;
	team->m_38 = a3;
	( (fn_00571a58_owner *)&gObject_0090b730.m_08 )->fn_00571a69( (int)&team );
	( (fn_004321ef_owner *)&gNetControl )->fn_004321ef( ( (fn_004321f9_owner *)&gNetControl )->fn_004321f9() + 1 );
}

// HYPOTHESIS: the global at 0x00c2f468, the object fn_00534f60_owner names; its name is not known.
// FUNCTION: STARFLEETOP 0x005354f4
tSetupScript g_00c2f468;

// FUNCTION: STARFLEETOP 0x005354fe
void fn_005354fe()
{
	atexit(fn_0053550a);
}

// HYPOTHESIS: the atexit destructor of g_00c2f468, written out because its registration above
// is claimed as a function of its own.
// FUNCTION: STARFLEETOP 0x0053550a
void fn_0053550a()
{
	g_00c2f468.~tSetupScript();
}
