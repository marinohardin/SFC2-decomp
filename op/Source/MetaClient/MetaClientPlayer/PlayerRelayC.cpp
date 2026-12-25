// Unit:      Source/MetaClient/MetaClientPlayer/PlayerRelayC.cpp
// Functions: 0x005ffa4b to 0x005ffa4b, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tPlayerRelayCCreator.h"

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

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005ffa4b
bool tPlayerRelayC::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_slot7();
	fn_0042a480_object* character = &(fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
#line 46
	validate( character );

	tNotifierAgent agent;
	agent.fn_005cc3b6( *(const nSwitch::tUniqueName*)fn_slot8(), 2, character->FUN_0042a9ba() );
	agent.fn_005cc16d( *(const nSwitch::tUniqueName*)fn_slot8(), 3, character->FUN_0042a9ba() );
	agent.fn_005cc1e2( *(const nSwitch::tUniqueName*)fn_slot8(), 4, character->FUN_0042a9ba() );
	agent.fn_005cc257( *(const nSwitch::tUniqueName*)fn_slot8(), 4, character->FUN_0042a9ba() );
	agent.fn_005cc2cc( *(const nSwitch::tUniqueName*)fn_slot8(), 5, character->FUN_0042a9ba() );
	agent.fn_005cc341( *(const nSwitch::tUniqueName*)fn_slot8(), 6, character->FUN_0042a9ba() );
	agent.fn_005cc42b( *(const nSwitch::tUniqueName*)fn_slot8(), 3, character->FUN_0042a9ba() );
	agent.fn_005cc4a0( *(const nSwitch::tUniqueName*)fn_slot8(), 7, character->FUN_0042a9ba() );
	agent.fn_005cc515( *(const nSwitch::tUniqueName*)fn_slot8(), 8, character->FUN_0042a9ba() );

#line 76
	validate( fMyAddress );
	( (nSwitch::tSwitch*)field_cc )->fn_00714000( fMyAddress, 2, NULL );
	( (nSwitch::tSwitch*)field_cc )->fn_00714000( fMyAddress, 4, NULL );
	return false;
}
#line 90 "PlayerRelayC.cpp"
