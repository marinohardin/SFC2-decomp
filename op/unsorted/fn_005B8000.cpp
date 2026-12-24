// Unit:      unsorted/fn_005B8000.cpp
// Functions: 0x005b8060 to 0x005b8bb0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005b76c9_class.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: as in unsorted/fn_005B7000.cpp, the SDK's inline Leave with throw(): the original sets
// no unwind state before the guard's release.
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

// FUNCTION: STARFLEETOP 0x005b89d8
void fn_005b76c9_class::fn_005b89d8( nDatabase::tID id, int32 x, int32 y )
{
	tOptex::tGuard guard( &m_18 );

	fn_005bbd62_value& value = m_ac.fn_005bbd62( id );
	value.m_10.fn_005b6b62( x, y );
}
