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
#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/tObject_0092deb4.h"
#include "Common/MemberCallback.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005f0775_owner.h"
#include "unsorted/nStoredProcedureArguments__tPushMatchedMission.h"
#include "unsorted/nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/fn_005d2a41_Object.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005eff19.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}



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

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// PlayerRelayC.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: the same for the folded pointer to the mission's results, as in
// unsorted/fn_005F0000.cpp.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol. The original's two
// validates are spelled out with their __FILE__ and __LINE__.
// FUNCTION: STARFLEETOP 0x005efd2a
tMissionRelayC::tMissionRelayC( void* param_1 ) :
	field_d0( (int32u)param_1 ),
	field_16c( new tMissionCompleteResults )
{
	if( !( field_d0 ) )
	{
		nException::tValidationFailed failed( "fControl",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Source\\MetaClient\\MetaClientMission\\MissionRelayC.cpp", 48 );
		failed.ReportException();
	}
	fn_0042a480_object* character = &(fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
	if( !( character ) )
	{
		nException::tValidationFailed failed( "character",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Source\\MetaClient\\MetaClientMission\\MissionRelayC.cpp", 51 );
		failed.ReportException();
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

// FUNCTION: STARFLEETOP 0x005eff19
void tMissionRelayC::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 2, new tMemberCallback< tMissionRelayC, nSwitch::tAsyncProcedure** >( this, fn_005f00a7 ) );
	fn_0071b620( 3, new tMemberCallback< tMissionRelayC, nSwitch::tAsyncProcedure** >( this, fn_005f0111 ) );
	fn_0071b620( 4, new tMemberCallback< tMissionRelayC, nSwitch::tAsyncProcedure** >( this, fn_005f017b ) );
	fn_0071b620( 5, new tMemberCallback< tMissionRelayC, nSwitch::tAsyncProcedure** >( this, fn_005f01df ) );
	fn_0071b620( 6, new tMemberCallback< tMissionRelayC, nSwitch::tAsyncProcedure** >( this, fn_005f023e ) );
	fn_0071b620( 7, new tMemberCallback< tMissionRelayC, nSwitch::tAsyncProcedure** >( this, fn_005f003d ) );
	guard.Leave();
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

// MATCH-ONLY: the casts name the folded operator* (0x00604259) and mStrLen (0x00716950, the
// request's vfunction9) by their one symbol. The original's validate is spelled out with its
// __FILE__ and __LINE__.
// HYPOTHESIS: the response's third argument is the request's address; its constructor, which does
// not read it, is claimed with an int32 there.
// FUNCTION: STARFLEETOP 0x005f032d
void tMissionRelayC::fn_005f032d( nStoredProcedureArguments::tPushMatchedMission request, bool accepted )
{
	tOptex::tGuard guard( &field_b8 );

	nStoredProcedureArguments::tPushMatchedMission::tResponse response( fMyAddress, 6, (int32)&request, accepted,
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
	if( !( request.vfunction8() ) )
	{
		nException::tValidationFailed failed( "mission.GetReturnID()",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Source\\MetaClient\\MetaClientMission\\MissionRelayC.cpp", 200 );
		failed.ReportException();
	}
	( (nSwitch::tSwitch*)field_cc )->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
	( (fn_005f0775_owner*)this )->fn_005f06f5( request.m_18 );
}

// MATCH-ONLY: the casts name the folded Lock (0x0042c709) and operator* (0x00604259) by their one
// symbol; the guarded object is a tMissionCompleteResults. The original's three validates are
// spelled out with their expressions, __FILE__ and __LINE__.
// FUNCTION: STARFLEETOP 0x005f04b2
void tMissionRelayC::fn_005f04b2( bool wasHost )
{
	tOptex::tGuard guard( &field_b8 );

	nStoredProcedureArguments::tReadyToPlayRequest::tResponse missionComplete(
		(tMissionCompleteResults&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_16c ).Lock(),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa0b(),
		wasHost );
	if( !( missionComplete.m_30.m_20.size() > 0 ) )
	{
		nException::tValidationFailed failed( "missionComplete.fMissionCompleteResults.fTeamMissionCompleteResults.size() > 0",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Source\\MetaClient\\MetaClientMission\\MissionRelayC.cpp", 219 );
		failed.ReportException();
	}
	if( !( ( ! wasHost ) || ( missionComplete.m_30.m_20.size() > 1 ) ) )
	{
		nException::tValidationFailed failed( "( ! wasHost ) || ( missionComplete.fMissionCompleteResults.fTeamMissionCompleteResults.size() > 1 )",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Source\\MetaClient\\MetaClientMission\\MissionRelayC.cpp", 220 );
		failed.ReportException();
	}
	if( !( wasHost || ( missionComplete.m_30.m_20.size() == 1 ) ) )
	{
		nException::tValidationFailed failed( "wasHost || ( missionComplete.fMissionCompleteResults.fTeamMissionCompleteResults.size() == 1 )",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Source\\MetaClient\\MetaClientMission\\MissionRelayC.cpp", 221 );
		failed.ReportException();
	}
	( (nSwitch::tSwitch*)field_cc )->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d30c2().Get(), 2, &missionComplete );
}
