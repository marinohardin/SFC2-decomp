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

// HYPOTHESIS: the 0x98-byte object built at the call site; the symbol table calls its constructor
// (0x005885dd) tMemberCallback<nAsyncShipProcedures::tRepairShips,nDataStore::tBuffer const*>, which
// does not fit a one-argument constructor. Real name and header unknown.
class tMemberCallback_tRepairShips {
public:
	tMemberCallback_tRepairShips( void* a );
	char pad00[0x98];
};

// HYPOTHESIS: the 0xf0-byte object built at the call site; the symbol table calls its constructor
// (0x005898ff) tMemberCallback<nAsyncShipProcedures::tUpdateStores,nDataStore::tBuffer const*>, which
// does not fit a one-argument constructor. Real name and header unknown.
class tMemberCallback_tUpdateStores {
public:
	tMemberCallback_tUpdateStores( void* a );
	char pad00[0xf0];
};

// HYPOTHESIS: the 0x88-byte object built at the call site; the symbol table calls its constructor
// (0x00586842) unnamed in the symbol table (fn_00586842), which
// does not fit a one-argument constructor. Real name and header unknown.
class tMemberCallback_fn_00586842 {
public:
	tMemberCallback_fn_00586842( void* a );
	char pad00[0x88];
};

// The 0x68-byte object of 0x0058e136 is nAsyncShipProcedures::tScrapShips.
#include "unsorted/nAsyncShipProcedures__tScrapShips.h"
class tMemberCallback_tScrapShips;






// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_0058e001_owner {
public:
	void fn_0058e001( tMemberCallback_tRepairShips** out );
	void fn_0058e068( tMemberCallback_tUpdateStores** out );
	void fn_0058e0cf( tMemberCallback_fn_00586842** out );
	void fn_0058e136( tMemberCallback_tScrapShips** out );
	unsigned char fn_0058e001_pad0[ 0xb8 ];
	tOptex fAccess;
};

// FUNCTION: STARFLEETOP 0x0058e001
void fn_0058e001_owner::fn_0058e001( tMemberCallback_tRepairShips** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new tMemberCallback_tRepairShips( this );
}

// FUNCTION: STARFLEETOP 0x0058e068
void fn_0058e001_owner::fn_0058e068( tMemberCallback_tUpdateStores** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new tMemberCallback_tUpdateStores( this );
}

// FUNCTION: STARFLEETOP 0x0058e0cf
void fn_0058e001_owner::fn_0058e0cf( tMemberCallback_fn_00586842** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new tMemberCallback_fn_00586842( this );
}

// FUNCTION: STARFLEETOP 0x0058e136
void fn_0058e001_owner::fn_0058e136( tMemberCallback_tScrapShips** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = (tMemberCallback_tScrapShips*) new nAsyncShipProcedures::tScrapShips( this );
}
