// Unit:      unsorted/fn_005CF1AF.cpp
// Functions: 0x005cf1af to 0x005cf1af, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMessengerRelayS.h"
#include "Switch/AsyncProcedure.h"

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

// Name from the exe's RTTI (.?AVtRelayMessage@nAsyncMessengerProcedures@@). HYPOTHESIS: only the
// size the relay allocates is known.
namespace nAsyncMessengerProcedures { class tRelayMessage : public nSwitch::tAsyncProcedure
	{
	public:
		tRelayMessage();

		unsigned char field_44[ 0x80 - sizeof( nSwitch::tAsyncProcedure ) ];
	};
}

// FUNCTION: STARFLEETOP 0x005cf1af
void tMessengerRelayS::fn_005cf1af( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncMessengerProcedures::tRelayMessage();
}
