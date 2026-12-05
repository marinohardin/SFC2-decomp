// Unit:      unsorted/tMessengerRelayS.cpp
// Functions: 0x005cf097 to 0x005cf148, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/DataHandler.h"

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

// Name from the exe's RTTI.
// HYPOTHESIS: the direct base is not recovered (nSwitch::tAsyncDataHandler, declared nowhere yet,
// would account for the word at +0xb4 and slot 11); member and slot names are not recovered.
class tMessengerRelayS : public nSwitch::tDataHandler
{
public:
	virtual void fn_slot4();
	// Slot 11 of the vtable at 0x007b4704.
	virtual void fn_slot11( int32u arg, tCallback<nSwitch::tAsyncProcedure**>* callback );

	void fn_005cf1af( nSwitch::tAsyncProcedure** result );

protected:
	int32u	f_b4;
	tOptex	f_b8;
};

// FUNCTION: STARFLEETOP 0x005cf148
void tMessengerRelayS::fn_slot4()
{
	tOptex::tGuard guard( &f_b8 );
	fn_slot11( 2, new tMemberCallback<tMessengerRelayS,nSwitch::tAsyncProcedure**>( this, &tMessengerRelayS::fn_005cf1af ) );
}
