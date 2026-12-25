// Unit:      unsorted/fn_00535000.cpp
// Functions: 0x005351c1 to 0x005354fe, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define fn_00535000_cpp	// MATCH-ONLY: see vfunction38 in unsorted/tObject_0092deb4.h
#include "Tiger/tstring.h"
#include "unsorted/tSetupScript.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"

extern "C" int atexit(void (*func)(void));

void fn_0060d7c6();

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0053550a is not defined in a unit yet.
void fn_0053550a();

// FUNCTION: STARFLEETOP 0x005351c1
void tSetupScript::fn_005351c1( bool a1 )
{
	fn_005351f5( &m_4 );
	*( (char *)&m_4 + 0x3b8 ) = a1;
	*(int *)( (char *)&m_4 + 0x224 ) = m_2a54[2];
	gObject_0096ed60.fn_0052c03b( &m_4 );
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

// FUNCTION: STARFLEETOP 0x005354fe
void fn_005354fe()
{
	atexit(fn_0053550a);
}
