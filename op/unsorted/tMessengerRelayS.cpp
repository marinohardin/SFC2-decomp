// Unit:      unsorted/tMessengerRelayS.cpp
// Functions: 0x005cf097 to 0x005cf148, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"

// The SDK's template bodies, which Common/MemberCallback.h leaves to the units that instantiate
// them.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nSwitch { class tAsyncProcedure; }

#include "unsorted/tMessengerRelayS.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cf08b
void fn_005cf08b()
{
	atexit( fn_004bd431 );
}

// The constructor and destructor stand above Leave's body: the original calls it out of line
// in them.
// FUNCTION: STARFLEETOP 0x005cf097
tMessengerRelayS::tMessengerRelayS() :
	field_d0()
{
}

// FUNCTION: STARFLEETOP 0x005cf0d1
// FUNCTION: STARFLEETOP 0x005cf0ed
tMessengerRelayS::~tMessengerRelayS()
{
	field_b8.Enter();
	field_b8.Leave();
}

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

// FUNCTION: STARFLEETOP 0x005cf148
void tMessengerRelayS::fn_slot4()
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 2,new tMemberCallback<tMessengerRelayS,nSwitch::tAsyncProcedure**>( this, &tMessengerRelayS::fn_005cf1af ) );
}
