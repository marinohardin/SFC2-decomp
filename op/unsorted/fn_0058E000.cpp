// Unit:      unsorted/fn_0058E000.cpp
// Functions: 0x0058e001 to 0x0058e136, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"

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

#include "unsorted/nAsyncShipProcedures__tRepairShips.h"








// HYPOTHESIS: the 0xf0-byte object built at the call site; the symbol table calls its constructor
// (0x005898ff) tMemberCallback<nAsyncShipProcedures::tUpdateStores,nDataStore::tBuffer const*>, which
// does not fit a one-argument constructor. Real name and header unknown.
class tMemberCallback_tUpdateStores {
public:
	tMemberCallback_tUpdateStores( void* a );
	char pad00[0xf0];
};

// The 0x88-byte object of 0x0058e0cf is nAsyncShipProcedures::tAssignShip.
#include "unsorted/nAsyncShipProcedures__tAssignShip.h"







// The 0x68-byte object of 0x0058e136 is nAsyncShipProcedures::tScrapShips.
#include "unsorted/nAsyncShipProcedures__tScrapShips.h"
class tMemberCallback_tScrapShips;






#include "unsorted/fn_0058e001_owner.h"
// fn_0058e001_owner is in that header; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x0058e001
void fn_0058e001_owner::fn_0058e001( nAsyncShipProcedures::tRepairShips** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncShipProcedures::tRepairShips( this );
}

// FUNCTION: STARFLEETOP 0x0058e068
void fn_0058e001_owner::fn_0058e068( tMemberCallback_tUpdateStores** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new tMemberCallback_tUpdateStores( this );
}

// FUNCTION: STARFLEETOP 0x0058e0cf
void fn_0058e001_owner::fn_0058e0cf( nAsyncShipProcedures::tAssignShip** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncShipProcedures::tAssignShip( this );
}

// FUNCTION: STARFLEETOP 0x0058e136
void fn_0058e001_owner::fn_0058e136( tMemberCallback_tScrapShips** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = (tMemberCallback_tScrapShips*) new nAsyncShipProcedures::tScrapShips( this );
}
