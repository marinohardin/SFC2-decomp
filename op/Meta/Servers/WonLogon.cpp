// Unit:      Meta/Servers/WonLogon.cpp
// Functions: 0x005d5a6d to 0x005d6258, 16 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005d4ee3_class.h"

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. With the body in view the compiler knows Leave cannot
// throw, so the string getters below keep no unwind state for their return value.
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
				::SetEvent( fEvent );
		}
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005d5ee2
std::string fn_005d4ee3_class::fn_005d5ee2()
{
	tGuard guard( this );
	return field_184;
}

// FUNCTION: STARFLEETOP 0x005d5f4b
std::string fn_005d4ee3_class::fn_005d5f4b()
{
	tGuard guard( this );
	return field_194;
}
