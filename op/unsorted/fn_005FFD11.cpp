// Unit:      unsorted/fn_005FFD11.cpp
// Functions: 0x005ffd11 to 0x005fffd6, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterChange.h"
#include "unsorted/nAsyncClientPlayerProcedures__tPlayerTeleported.h"
#include "unsorted/nAsyncClientPlayerProcedures__tGetSupplyDockInfo.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterPrestigeChanged.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterBidsChanged.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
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

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under
// that lock; its name is not recovered.
class fn_005ffe5a_owner
{
public:
	void fn_005ffe5a( nAsyncClientPlayerProcedures::tCharacterChange** out );
	void fn_005ffeb9( nAsyncClientPlayerProcedures::tPlayerTeleported** out );
	void fn_005fff18( nAsyncClientPlayerProcedures::tGetSupplyDockInfo** out );
	void fn_005fff77( nAsyncClientPlayerProcedures::tCharacterPrestigeChanged** out );
	void fn_005fffd6( nAsyncClientPlayerProcedures::tCharacterBidsChanged** out );
	unsigned char fn_005ffe5a_pad0[ 0xb8 ];
	tOptex fAccess;
};

// FUNCTION: STARFLEETOP 0x005ffe5a
void fn_005ffe5a_owner::fn_005ffe5a( nAsyncClientPlayerProcedures::tCharacterChange** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerProcedures::tCharacterChange();
}

// FUNCTION: STARFLEETOP 0x005ffeb9
void fn_005ffe5a_owner::fn_005ffeb9( nAsyncClientPlayerProcedures::tPlayerTeleported** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerProcedures::tPlayerTeleported();
}

// FUNCTION: STARFLEETOP 0x005fff18
void fn_005ffe5a_owner::fn_005fff18( nAsyncClientPlayerProcedures::tGetSupplyDockInfo** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerProcedures::tGetSupplyDockInfo();
}

// FUNCTION: STARFLEETOP 0x005fff77
void fn_005ffe5a_owner::fn_005fff77( nAsyncClientPlayerProcedures::tCharacterPrestigeChanged** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerProcedures::tCharacterPrestigeChanged();
}

// FUNCTION: STARFLEETOP 0x005fffd6
void fn_005ffe5a_owner::fn_005fffd6( nAsyncClientPlayerProcedures::tCharacterBidsChanged** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerProcedures::tCharacterBidsChanged();
}
