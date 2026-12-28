// Unit:      Source/MetaClient/MetaClientMission/MissionRelayC.cpp
// Functions: 0x005efd2a to 0x005f04b2, 15 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tRelay.h"
class fn_005efe60_object;

// The class tRelay is in unsorted/tRelay.h; empty lines keep the line numbers.













#include "unsorted/tMissionRelayC.h"
#include "unsorted/nAsyncClientMissionProcedures__tClearMissionLists.h"
#include "unsorted/nAsyncClientMissionProcedures__tHostNewMissionMsg.h"
#include "unsorted/nAsyncClientMissionProcedures__tPlayNewMissionMsg.h"
#include "unsorted/nAsyncClientMissionProcedures__tReadyToPlayResponseMsg.h"
#include "unsorted/nAsyncClientMissionProcedures__tReceiveMissionLists.h"
#include "unsorted/nAsyncClientMissionProcedures__tDisplayCampaignEvent.h"
#include "unsorted/fn_00727690_objm30.h"
















inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The SDK's inline tOptex destructor, as in every unit; defined before its first use here so the
// compiler knows it cannot throw and sets no unwind state before the call, as in the original.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// FUNCTION: STARFLEETOP 0x005efe44
// FUNCTION: STARFLEETOP 0x005efe60
tMissionRelayC::~tMissionRelayC()
{
	tOptex::tGuard guard( &field_b8 );

	field_16c.Delete();
}

// FUNCTION: STARFLEETOP 0x005eff00
bool tMissionRelayC::vfunction4()
{
	field_b8.Enter();
	field_b8.Leave();
	return true;
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only, and its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. Defined here, after the destructor, which the body
// would change. The original sets no unwind state before the guard's release in the functions
// below, so the compiler had seen this body and knew Leave cannot throw.
inline void tOptex::Leave()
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

// FUNCTION: STARFLEETOP 0x005f003d
void tMissionRelayC::fn_005f003d( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );

	*result = new nAsyncClientMissionProcedures::tDisplayCampaignEvent( this, (void*)field_d0 );
}

// FUNCTION: STARFLEETOP 0x005f00a7
void tMissionRelayC::fn_005f00a7( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );

	*result = new nAsyncClientMissionProcedures::tHostNewMissionMsg( this, (void*)field_d0 );
}

// FUNCTION: STARFLEETOP 0x005f0111
void tMissionRelayC::fn_005f0111( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );

	*result = new nAsyncClientMissionProcedures::tPlayNewMissionMsg( this, (void*)field_d0 );
}

// FUNCTION: STARFLEETOP 0x005f017b
void tMissionRelayC::fn_005f017b( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );

	*result = new nAsyncClientMissionProcedures::tReceiveMissionLists( this );
}

// FUNCTION: STARFLEETOP 0x005f01df
void tMissionRelayC::fn_005f01df( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );

	*result = new nAsyncClientMissionProcedures::tClearMissionLists();
}

// FUNCTION: STARFLEETOP 0x005f023e
void tMissionRelayC::fn_005f023e( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );

	*result = new nAsyncClientMissionProcedures::tReadyToPlayResponseMsg( this, (void*)field_d0 );
}

// FUNCTION: STARFLEETOP 0x005f02a8
void tMissionRelayC::fn_005f02a8( nSwitch::tAddress address )
{
	tOptex::tGuard guard( &field_b8 );

	( (fn_00727690_objm30*)&field_120 )->fn_00716ff0( (int)&address );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005f0306
void tMissionRelayC::fn_005f0306( int32u value )
{
	field_b8.Enter();
	field_168 = value;
	field_b8.Leave();
}
