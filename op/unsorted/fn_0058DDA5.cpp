// Unit:      unsorted/fn_0058DDA5.cpp
// Functions: 0x0058dda5 to 0x0058df9d, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"

namespace nAsyncShipProcedures
{

	// Unit-local stand-in for the RTTI class nAsyncShipProcedures::tTurnBreak (ctor 0x00589515); the real name is declared in another unit. HYPOTHESIS: the parameter follows the sibling procedures of this namespace; only the size the owner allocates is known.
	class tAsyncShipProcedure_tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncShipProcedure_tTurnBreak( void* relay );

		unsigned char field_44[ 0xb8 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Unit-local stand-in for the RTTI class nAsyncShipProcedures::tInitialize (ctor 0x005880fb); the real name is declared in another unit. HYPOTHESIS: the parameter follows the sibling procedures of this namespace; only the size the owner allocates is known.
	class tAsyncShipProcedure_tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncShipProcedure_tInitialize( void* relay );

		unsigned char field_44[ 0x48 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

};
#include "unsorted/nAsyncShipProcedures__tCreateShips.h"
namespace nAsyncShipProcedures
{
	// tCreateShips is in unsorted/nAsyncShipProcedures__tCreateShips.h; empty lines keep the line
	// numbers.



	// Unit-local stand-in for the RTTI class nAsyncShipProcedures::tTradeInShip (ctor 0x00588f04); the real name is declared in another unit. HYPOTHESIS: the parameter follows the sibling procedures of this namespace; only the size the owner allocates is known.
	class tAsyncShipProcedure_tTradeInShip : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncShipProcedure_tTradeInShip( void* relay );

		unsigned char field_44[ 0xc4 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Unit-local stand-in for the RTTI class nAsyncShipProcedures::tGetSupplyDockInfo (ctor 0x00587af1); the real name is declared in another unit. HYPOTHESIS: the parameter follows the sibling procedures of this namespace; only the size the owner allocates is known.
	class tAsyncShipProcedure_tGetSupplyDockInfo : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncShipProcedure_tGetSupplyDockInfo( void* relay );

		unsigned char field_44[ 0x70 - sizeof( nSwitch::tAsyncProcedure ) ];
	};


	// Unit-local stand-in for the RTTI class nAsyncShipProcedures::tGetShips (ctor 0x0058784e); the real name is declared in another unit. HYPOTHESIS: the constructor takes no argument; only the size the owner allocates is known.
	class tAsyncShipProcedure_tGetShips : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncShipProcedure_tGetShips();

		unsigned char field_44[ 0x6c - sizeof( nSwitch::tAsyncProcedure ) ];
	};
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

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under that lock; its name is not recovered.
class fn_0058dda5_owner {
public:
	void fn_0058dda5( nAsyncShipProcedures::tAsyncShipProcedure_tTurnBreak** out );
	void fn_0058de0c( nAsyncShipProcedures::tAsyncShipProcedure_tInitialize** out );
	void fn_0058de70( nAsyncShipProcedures::tCreateShips** out );
	void fn_0058ded7( nAsyncShipProcedures::tAsyncShipProcedure_tGetShips** out );
	void fn_0058df36( nAsyncShipProcedures::tAsyncShipProcedure_tTradeInShip** out );
	void fn_0058df9d( nAsyncShipProcedures::tAsyncShipProcedure_tGetSupplyDockInfo** out );
	unsigned char fn_0058dda5_pad0[ 0xb8 ];
	tOptex fAccess;
};

// FUNCTION: STARFLEETOP 0x0058dda5
void fn_0058dda5_owner::fn_0058dda5( nAsyncShipProcedures::tAsyncShipProcedure_tTurnBreak** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncShipProcedures::tAsyncShipProcedure_tTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x0058de0c
void fn_0058dda5_owner::fn_0058de0c( nAsyncShipProcedures::tAsyncShipProcedure_tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncShipProcedures::tAsyncShipProcedure_tInitialize( this );
}

// FUNCTION: STARFLEETOP 0x0058de70
void fn_0058dda5_owner::fn_0058de70( nAsyncShipProcedures::tCreateShips** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncShipProcedures::tCreateShips( this );
}

// FUNCTION: STARFLEETOP 0x0058ded7
void fn_0058dda5_owner::fn_0058ded7( nAsyncShipProcedures::tAsyncShipProcedure_tGetShips** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncShipProcedures::tAsyncShipProcedure_tGetShips();
}

// FUNCTION: STARFLEETOP 0x0058df36
void fn_0058dda5_owner::fn_0058df36( nAsyncShipProcedures::tAsyncShipProcedure_tTradeInShip** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncShipProcedures::tAsyncShipProcedure_tTradeInShip( this );
}

// FUNCTION: STARFLEETOP 0x0058df9d
void fn_0058dda5_owner::fn_0058df9d( nAsyncShipProcedures::tAsyncShipProcedure_tGetSupplyDockInfo** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncShipProcedures::tAsyncShipProcedure_tGetSupplyDockInfo( this );
}
