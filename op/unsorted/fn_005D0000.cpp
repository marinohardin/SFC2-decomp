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

// HYPOTHESIS: the owner is unknown; the timer and its callback are used as tInfoCtlrS uses its
// own, and the optex at +0x20 guards both functions that use them.
class fn_005d01da_owner
{
public:
	void fn_005d01da();
	void fn_005d01ff();
	void fn_005d0314( const std::string& text );

	char	pad00[0x18];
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
