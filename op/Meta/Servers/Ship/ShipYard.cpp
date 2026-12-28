// Unit:      Meta/Servers/Ship/ShipYard.cpp
// Functions: 0x0058fe2b to 0x0058fe2b, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_00483376_owner.h"
#include "unsorted/fn_0058b434_owner.h"
#include "unsorted/tShip.h"
#include "unsorted/tShipYard.h"

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// unsorted/tClientCharacter.cpp.
// MATCH-ONLY: the original sets no unwind state before the guard's release; the SDK declares no
// throw().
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

// Builds a ship that fits the parameters and adds it to a list; false when there is none.
// HYPOTHESIS: the first parameter is the list of ships the new one is added to; the type its
// caller uses is kept. m_1c holds the ship specifications.
// FUNCTION: STARFLEETOP 0x0058fe2b
bool tShipYard::fn_0058fe2b( tShip& ship, tMetaSpecLoader::tCreateShipParams params )
{
	tOptex::tGuard guard( &m_04 );

	tShip newShip;
	bool created = ( (fn_0058b434_owner*)m_1c )->fn_0058be95( newShip, m_18, params, false );
	if( created )
	{
		( (fn_00483376_owner&)ship ).fn_00483376( (int)&newShip );
	}
	else
	{
#line 97
		validate( 0 );
#line 66 "ShipYard.cpp"
	}

	return created;
}
