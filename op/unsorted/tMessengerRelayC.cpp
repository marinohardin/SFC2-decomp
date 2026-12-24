#include "unsorted/tMessengerRelayCreator.h"

// The SDK's template bodies, which Common/MemberCallback.h leaves to the units that instantiate
// them.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nSwitch { class tAsyncProcedure; }

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// tClientCharacter.cpp.
// MATCH-ONLY: the original sets no unwind state before the guard's release; the SDK declares no
// throw().
inline void tOptex::Leave() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else if (--fpSharedInfo->fRecurseCount > 0) {
			::InterlockedDecrement(&fpSharedInfo->fLockCount);
		} else {
			fpSharedInfo->fThreadId = 0;
			if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
				::SetEvent(fEvent);
		}
	}
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// HYPOTHESIS: the callback's target, declared as in unsorted/fn_00601747.cpp; it is this relay
// under a placeholder name.
class fn_00601747_class
{
public:
	void fn_00601747( tMetaClientCreator** result );
};

// FUNCTION: STARFLEETOP 0x00601669
tMessengerRelayC::tMessengerRelayC()
{
}

// FUNCTION: STARFLEETOP 0x0060167b
// FUNCTION: STARFLEETOP 0x00601697
tMessengerRelayC::~tMessengerRelayC()
{
	field_b8.Enter();
	field_b8.Leave();
}

// MATCH-ONLY: the casts name the callback's target and give its argument the base's type.
// FUNCTION: STARFLEETOP 0x006016e0
void tMessengerRelayC::fn_slot4()
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 2,new tMemberCallback<fn_00601747_class,nSwitch::tAsyncProcedure**>( reinterpret_cast<fn_00601747_class*>( this ), reinterpret_cast<void (fn_00601747_class::*)( nSwitch::tAsyncProcedure** )>( &fn_00601747_class::fn_00601747 ) ) );
}
