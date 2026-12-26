// Unit:      unsorted/fn_005D0000.cpp
// Functions: 0x005d004c to 0x005d03d2, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include <sstream>
#include <string>

#include "Common/Log/LogStream.h"
#include "Common/Thread/Optex.h"
#include "Common/Timer/Timer.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_0052aad3_Iterator.h"
#include "unsorted/tExtractor.h"
#include "unsorted/tVerification.h"

// MATCH-ONLY: the SDK's inline tOptex::Leave with its body in view (the game's copy is 0x004297fa,
// claimed in tClientCharacter.cpp). 0x005d004c and 0x005d024a set no unwind state before the
// guard's release, so the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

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

// Defined in unsorted/fn_00582000.cpp (0x00582926).
namespace std
{
template<> void _Random_shuffle( char* _F, char* _L, int* );
};

std::pair<char*, char*> fn_005d03d2( std::string& text );

// HYPOTHESIS: the owner is unknown; the timer and its callback are used as tInfoCtlrS uses its
// own, and the optex at +0x20 guards both functions that use them.
class fn_005d01da_owner
{
public:
	void fn_005d004c();
	void fn_005d01da();
	void fn_005d01ff();
	std::string fn_005d024a();
	void fn_005d0314( const std::string& text );
	bool fn_005d037d( int a, int b );

	char	pad00[4];
	tVerification*	m_04;
	char	pad08[0x10];
	tTimer*	m_18;
	tTimer::iTimerCallback*	m_1c;
	tOptex	m_20;
};

// FUNCTION: STARFLEETOP 0x005d004c
void fn_005d01da_owner::fn_005d004c()
{
	tOptex::tGuard guard( &m_20 );
	tExtractor extractor;
	std::stringstream path;

	fn_00404e8a( path, extractor.GetRawPathFromPathAndFilename( extractor.GetFullyQualifiedExecutablePath() ) );
	path << "\\Assets\\ValidatedClientFiles";
	m_04->fn_005d0bac( path.str(), "*.*" );
	nLog::info << "VALIDATING for these files: " << nLog::report;

	// HYPOTHESIS: 0x0055e60f is one folded body, claimed on another class; here it returns the
	// verification's map at +0x0c.
	typedef std::map<std::string, int, fn_0055dd78_less> tMap;
	const tMap& map = *(const tMap*)( (c_00427db2*)m_04 )->fn_0055e60f();

	for( tMap::const_iterator it = map.begin(); it != map.end(); ( (fn_0052aad3_Iterator*)&it )->fn_0052aad3() )
	{
		fn_005d0314( it->first );
	}
}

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

// HYPOTHESIS: 0x005d024a copies the two ends through the address 0x005d03d2 returns, as an inline
// function that takes the pair by value does; its name is not known.
inline void fn_005d024a_shuffle( std::pair<char*, char*> range )
{
	std::random_shuffle( range.first, range.second );
}

// FUNCTION: STARFLEETOP 0x005d024a
std::string fn_005d01da_owner::fn_005d024a()
{
	tOptex::tGuard guard( &m_20 );
	std::string text( "lksadfjpoqiwejfoasijfalsdjfow" );

	fn_005d024a_shuffle( fn_005d03d2( text ) );
	return text;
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
