// Unit:      unsorted/fn_005A7E55.cpp
// Functions: 0x005a7e55 to 0x005a7fee, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"

namespace nAsyncEconomyProcedures
{

	// Unit-local stand-in for the RTTI class nAsyncEconomyProcedures::tInitialize (ctor 0x005a6af5); the real name is declared in another unit. HYPOTHESIS: the parameter follows the sibling procedures of this namespace; only the size the owner allocates is known.
	class tAsyncEconomyProcedure_tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncEconomyProcedure_tInitialize( void* relay );

		unsigned char field_44[ 0x48 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Unit-local stand-in for the RTTI class nAsyncEconomyProcedures::tTurnBreak (ctor 0x005a6ebf); the real name is declared in another unit. HYPOTHESIS: the parameter follows the sibling procedures of this namespace; only the size the owner allocates is known.
	class tAsyncEconomyProcedure_tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncEconomyProcedure_tTurnBreak( void* relay );

		unsigned char field_44[ 0xdc - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Name from the exe's RTTI (ctor 0x005a67bd). HYPOTHESIS: the parameter follows the sibling procedures of this namespace; only the size the owner allocates is known.
	class tGetAuctionShips : public nSwitch::tAsyncProcedure
	{
	public:
		tGetAuctionShips( void* relay );

		unsigned char field_44[ 0x84 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Unit-local stand-in for the RTTI class nAsyncEconomyProcedures::tBidRequest (ctor 0x005a648e); the real name is declared in another unit. HYPOTHESIS: the parameter follows the sibling procedures of this namespace; only the size the owner allocates is known.
	class tAsyncEconomyProcedure_tBidRequest : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncEconomyProcedure_tBidRequest( void* relay );

		unsigned char field_44[ 0xa8 - sizeof( nSwitch::tAsyncProcedure ) ];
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
class fn_005a7e55_owner {
public:
	void fn_005a7e55( nAsyncEconomyProcedures::tAsyncEconomyProcedure_tInitialize** out );
	void fn_005a7eb9( nAsyncEconomyProcedures::tAsyncEconomyProcedure_tTurnBreak** out );
	void fn_005a7f20( nAsyncEconomyProcedures::tGetAuctionShips** out );
	void fn_005a7f87( nAsyncEconomyProcedures::tAsyncEconomyProcedure_tBidRequest** out );
	unsigned char fn_005a7e55_pad0[ 0xb8 ];
	tOptex fAccess;
};

// FUNCTION: STARFLEETOP 0x005a7e55
void fn_005a7e55_owner::fn_005a7e55( nAsyncEconomyProcedures::tAsyncEconomyProcedure_tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncEconomyProcedures::tAsyncEconomyProcedure_tInitialize( this );
}

// FUNCTION: STARFLEETOP 0x005a7eb9
void fn_005a7e55_owner::fn_005a7eb9( nAsyncEconomyProcedures::tAsyncEconomyProcedure_tTurnBreak** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncEconomyProcedures::tAsyncEconomyProcedure_tTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x005a7f20
void fn_005a7e55_owner::fn_005a7f20( nAsyncEconomyProcedures::tGetAuctionShips** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncEconomyProcedures::tGetAuctionShips( this );
}

// FUNCTION: STARFLEETOP 0x005a7f87
void fn_005a7e55_owner::fn_005a7f87( nAsyncEconomyProcedures::tAsyncEconomyProcedure_tBidRequest** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncEconomyProcedures::tAsyncEconomyProcedure_tBidRequest( this );
}

#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"

// HYPOTHESIS: steps a counter and wraps it to the value fn_005a8000 gives (-1) once it reaches 16.
// FUNCTION: STARFLEETOP 0x005a7fee
int32 tEconomyRelayS::fn_005a7fee( int32 param_1 )
{
	int32 next = param_1 + 1;
	if ( next >= 16 )
	{
		next = fn_005a8000();
	}
	return next;
}
