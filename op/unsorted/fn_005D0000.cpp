// Unit:      unsorted/fn_005D0000.cpp
// Functions: 0x005d004c to 0x005d03d2, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/Log/LogStream.h"
#include "Common/Thread/Optex.h"
#include "Common/Timer/Timer.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

int fn_006c1960( int param );
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

extern int g_00c388c8;

// HYPOTHESIS: the object at +4 of the owner below; only the member 0x005d037d calls is known.
class fn_005d0aab_object
{
public:
	bool fn_005d0aab( int a, int b );
};

// HYPOTHESIS: the owner is unknown; the timer and its callback are used as tInfoCtlrS uses its
// own, and the optex at +0x20 guards both functions that use them.
class fn_005d01da_owner
{
public:
	void fn_005d01da();
	void fn_005d01ff();
	void fn_005d0314( const std::string& text );
	bool fn_005d037d( int a, int b );

	char	pad00[4];
	fn_005d0aab_object*	m_04;
	char	pad08[0x10];
	tTimer*	m_18;
	tTimer::iTimerCallback*	m_1c;
	tOptex	m_20;
};

// FUNCTION: STARFLEETOP 0x005d01da
void fn_005d01da_owner::fn_005d01da()
{
	if( fn_006c1960( g_00c388c8 ) != 0 )
	{
		throw;
	}
	fn_005d01ff();
}

// FUNCTION: STARFLEETOP 0x005d01ff
void fn_005d01da_owner::fn_005d01ff()
{
	tOptex::tGuard guard( &m_20 );

	m_18->StartTimer( 75, 75, m_1c, 0 );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005d0314
void fn_005d01da_owner::fn_005d0314( const std::string& text )
{
	tOptex::tGuard guard( &m_20 );

	fn_00404e8a( nLog::info, text ) << nLog::report;
	guard.Leave();
}

// HYPOTHESIS: the class is the one whose optex is at +0x20, as the functions above.
// FUNCTION: STARFLEETOP 0x005d037d
bool fn_005d01da_owner::fn_005d037d( int a, int b )
{
	tOptex::tGuard guard( &m_20 );
	bool result = false;

	if( m_04->fn_005d0aab( a, b ) )
	{
		result = true;
	}
	guard.Leave();
	return result;
}

// HYPOTHESIS: the two ends of a string's characters; the result's type and the function's name
// are not known.
// HYPOTHESIS: differs in the order of two loads, the string's pointer and the saved start.
// FUNCTION: STARFLEETOP 0x005d03d2
std::pair<char*, char*> fn_005d03d2( std::string& text )
{
	std::pair<char*, char*> range;
	char* start = text.begin();

	range.first = text.begin();
	char* last = start + text.size();
	range.second = start != 0 ? last : 0;

	return range;
}
