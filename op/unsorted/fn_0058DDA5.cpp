// Unit:      unsorted/fn_0058DDA5.cpp
// Functions: 0x0058dda5 to 0x0058df9d, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"

namespace nAsyncShipProcedures
{

};
#include "unsorted/nAsyncShipProcedures__tTurnBreak.h"
namespace nAsyncShipProcedures
{





};
#include "unsorted/nAsyncShipProcedures__tInitialize.h"
namespace nAsyncShipProcedures
{





};
#include "unsorted/nAsyncShipProcedures__tCreateShips.h"
namespace nAsyncShipProcedures
{
	// tCreateShips is in unsorted/nAsyncShipProcedures__tCreateShips.h; empty lines keep the line
	// numbers.












};
#include "unsorted/nAsyncShipProcedures__tGetSupplyDockInfo.h"
#include "unsorted/nAsyncShipProcedures__tTradeInShip.h"
namespace nAsyncShipProcedures
{






};
#include "unsorted/nAsyncShipProcedures__tGetShips.h"
namespace nAsyncShipProcedures
{




};

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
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

#include "unsorted/fn_0058dda5_owner.h"
// fn_0058dda5_owner is in that header; empty lines keep the line numbers.











// FUNCTION: STARFLEETOP 0x0058dda5
void fn_0058dda5_owner::dc_CreateTurnBreakProcedure( nAsyncShipProcedures::tTurnBreak** procedure )
{
	tOptex::tGuard guard( &fAccess );
	*procedure = new nAsyncShipProcedures::tTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x0058de0c
void fn_0058dda5_owner::dc_CreateInitializeProcedure( nAsyncShipProcedures::tInitialize** procedure )
{
	tOptex::tGuard guard( &fAccess );
	*procedure = new nAsyncShipProcedures::tInitialize( this );
}

// FUNCTION: STARFLEETOP 0x0058de70
void fn_0058dda5_owner::dc_CreateCreateShipsProcedure( nAsyncShipProcedures::tCreateShips** procedure )
{
	tOptex::tGuard guard( &fAccess );
	*procedure = new nAsyncShipProcedures::tCreateShips( this );
}

// FUNCTION: STARFLEETOP 0x0058ded7
void fn_0058dda5_owner::dc_CreateGetShipsProcedure( nAsyncShipProcedures::tGetShips** procedure )
{
	tOptex::tGuard guard( &fAccess );
	*procedure = new nAsyncShipProcedures::tGetShips();
}

// FUNCTION: STARFLEETOP 0x0058df36
void fn_0058dda5_owner::dc_CreateTradeInShipProcedure( nAsyncShipProcedures::tTradeInShip** procedure )
{
	tOptex::tGuard guard( &fAccess );
	*procedure = new nAsyncShipProcedures::tTradeInShip( this );
}

// FUNCTION: STARFLEETOP 0x0058df9d
void fn_0058dda5_owner::dc_CreateGetSupplyDockInfoProcedure( nAsyncShipProcedures::tGetSupplyDockInfo** procedure )
{
	tOptex::tGuard guard( &fAccess );
	*procedure = new nAsyncShipProcedures::tGetSupplyDockInfo( this );
}
