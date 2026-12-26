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
#include "unsorted/tPlayerRelayCCreator.h"
#include "unsorted/fn_00600035_owner.h"
#include "Common/MemberCallback.h"
#include "Switch/AsyncProcedure.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005ffd11.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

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

typedef void (tPlayerRelayC::*fn_005ffd11_function)( nSwitch::tAsyncProcedure** result );

// MATCH-ONLY: the casts name the targets as their claims do, on the two placeholder classes, and
// give their argument the base's type.
// FUNCTION: STARFLEETOP 0x005ffd11
void tPlayerRelayC::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 2, new tMemberCallback< tPlayerRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005ffd11_function >( &fn_005ffe5a_owner::fn_005ffe5a ) ) );
	fn_0071b620( 3, new tMemberCallback< tPlayerRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005ffd11_function >( &fn_005ffe5a_owner::fn_005ffeb9 ) ) );
	fn_0071b620( 5, new tMemberCallback< tPlayerRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005ffd11_function >( &fn_005ffe5a_owner::fn_005fff77 ) ) );
	fn_0071b620( 6, new tMemberCallback< tPlayerRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005ffd11_function >( &fn_005ffe5a_owner::fn_005fffd6 ) ) );
	fn_0071b620( 7, new tMemberCallback< tPlayerRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005ffd11_function >( &fn_00600035_owner::fn_00600035 ) ) );
	fn_0071b620( 8, new tMemberCallback< tPlayerRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005ffd11_function >( &fn_00600035_owner::fn_00600094 ) ) );
	fn_0071b620( 4, new tMemberCallback< tPlayerRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005ffd11_function >( &fn_005ffe5a_owner::fn_005fff18 ) ) );
}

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
