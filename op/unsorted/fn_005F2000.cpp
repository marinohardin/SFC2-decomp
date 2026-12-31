// Unit:      unsorted/fn_005F2000.cpp
// Functions: 0x005f21ef to 0x005f22f2, 5 in op/UNITS.tsv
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

struct fn_0060810e_entry;

// HYPOTHESIS: a global optex at 0x00c39730 guarding the globals read below; the original's
// names are not known.
#include "unsorted/g_00c39730_Owner.h"
extern fn_0060810e_entry g_00877f18;
extern long g_00877f98;

// FUNCTION: STARFLEETOP 0x005f21ef
fn_0060810e_entry* fn_005f21ef()
{
	tOptex::tGuard guard( &g_00c39730_Owner::g_00c39730 );

	return &g_00877f18;
}

// FUNCTION: STARFLEETOP 0x005f220a
int fn_005f220a()
{
	tOptex::tGuard guard( &g_00c39730_Owner::g_00c39730 );

	return g_00877f98;
}

#include "unsorted/nAsyncClientShipProcedures__tGetShipsResponse.h"








#include "unsorted/nAsyncClientShipProcedures__tBidResponse.h"








#include "unsorted/nAsyncClientShipProcedures__tCharacterChanged.h"








#include "unsorted/fn_005f222a_owner.h"









// FUNCTION: STARFLEETOP 0x005f222a
void fn_005f222a_owner::fn_005f222a( nAsyncClientShipProcedures::tGetShipsResponse** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientShipProcedures::tGetShipsResponse( this );
}

// FUNCTION: STARFLEETOP 0x005f228e
void fn_005f222a_owner::fn_005f228e( nAsyncClientShipProcedures::tBidResponse** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientShipProcedures::tBidResponse( this );
}

// FUNCTION: STARFLEETOP 0x005f22f2
void fn_005f222a_owner::fn_005f22f2( nAsyncClientShipProcedures::tCharacterChanged** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientShipProcedures::tCharacterChanged( this );
}
