// Unit:      unsorted/tMetaClientMapPanel.cpp
// Functions: 0x005e5041 to 0x005e57b2, 17 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientMapPanel.h"
#include "Switch/AsyncProcedure.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tMapChange.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tRequestLogonInformation.h"
#include "unsorted/nAsyncClientMapProcedures__tTurnBreak.h"
#include "unsorted/nAsyncClientMapProcedures__tPlayerChange.h"
#include "unsorted/nAsyncClientMapProcedures__tInitialize.h"
#include "unsorted/nAsyncClientMapProcedures__tReceiveMapData.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tMoveResponse.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tGetEmpireInfo.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tUpdateFleetIcons.h"
// The class is in unsorted/nAsyncClientMapProcedures__tTurnBreak.h; empty lines keep the line numbers.














// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "Common/MemberCallback.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// The destructor (0x005e506f) is in Source/MetaClient/MetaClientMap/MetaViewPortHandler.cpp.

// HYPOTHESIS: 0x005e505d is the destructor of a class whose only member with a destructor is a
// tHexPoint at +0x10; the class is not identified.
class fn_005e505d_class
{
public:
	~fn_005e505d_class();
	unsigned char field_0[ 0x10 ];
	tHexPoint field_10;
};

// MATCH-ONLY: the original most likely let the compiler generate this destructor; it is written
// out so that the claim has a line of its own.
// FUNCTION: STARFLEETOP 0x005e505d
fn_005e505d_class::~fn_005e505d_class()
{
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

// MATCH-ONLY: the SDK's inline tOptex destructor, as in MetaViewPortHandler.cpp; defined before its
// first use so the compiler knows it cannot throw and sets no unwind state before the call.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tNotifierAgent.h"
#include "Common/Thread/AccessPointer.h"
#include "unsorted/tAccessPointer_0060422e.h"
// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as in MetaViewPortHandler.cpp.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// HYPOTHESIS: the word slot 8 returns the address of starts the relay's tUniqueName.
// FUNCTION: STARFLEETOP 0x005e51db
bool tMetaClientMapPanel::fn_slot3( void )
{
	tOptex::tGuard guard( &field_dc );
	fn_005d3c14();
	{
		tNotifierAgent agent;
		agent.fn_005cc58a( *(const nSwitch::tUniqueName*) fn_slot8(), 7, ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
	}
	guard.Leave();
	return false;
}

// HYPOTHESIS: seven of the callbacks are claimed with the type of the procedure they make, hence
// the casts.
// FUNCTION: STARFLEETOP 0x005e5296
void tMetaClientMapPanel::fn_slot4( void )
{
	typedef tMemberCallback< tMetaClientMapPanel, nSwitch::tAsyncProcedure** > tFactory;
	tOptex::tGuard guard( &field_dc );
	fn_0071b620( 0, new tFactory( this, fn_005e5497 ) );
	fn_0071b620( 1, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &tMetaClientMapPanel::fn_005e5430 ) ) );
	fn_0071b620( 2, new tFactory( this, fn_005e54fb ) );
	fn_0071b620( 3, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &tMetaClientMapPanel::fn_005e555f ) ) );
	fn_0071b620( 4, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &tMetaClientMapPanel::fn_005e55be ) ) );
	fn_0071b620( 5, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &tMetaClientMapPanel::fn_005e5622 ) ) );
	fn_0071b620( 6, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &tMetaClientMapPanel::fn_005e5686 ) ) );
	fn_0071b620( 7, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &tMetaClientMapPanel::fn_005e56ea ) ) );
	fn_0071b620( 8, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &tMetaClientMapPanel::fn_005e574e ) ) );
	guard.Leave();
}

// HYPOTHESIS: a member of the panel (it locks the optex at +0xdc and passes itself on).
// FUNCTION: STARFLEETOP 0x005e5430
void tMetaClientMapPanel::fn_005e5430( nAsyncClientMapProcedures::tTurnBreak** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tTurnBreak( this );
}

// HYPOTHESIS: a member of the panel, as 0x005e5430; the relay's class is the one the constructor takes.
// FUNCTION: STARFLEETOP 0x005e5497
void tMetaClientMapPanel::fn_005e5497( nSwitch::tAsyncProcedure** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tInitialize( reinterpret_cast<fn_005e5bd7_class*>( this ) );
}

// HYPOTHESIS: a member of the panel, as 0x005e5430.
// FUNCTION: STARFLEETOP 0x005e54fb
void tMetaClientMapPanel::fn_005e54fb( nSwitch::tAsyncProcedure** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tReceiveMapData( this );
}

// HYPOTHESIS: a member of the panel, as 0x005e5430 (it locks the optex at +0xdc).
// FUNCTION: STARFLEETOP 0x005e555f
void tMetaClientMapPanel::fn_005e555f( nAsyncClientMapProcedures::tMapChange** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tMapChange();
}

// HYPOTHESIS: a member of the panel, as 0x005e5430; the relay's class is the one the constructor takes.
// FUNCTION: STARFLEETOP 0x005e55be
void tMetaClientMapPanel::fn_005e55be( nAsyncClientMapProcedures::tMoveResponse** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tMoveResponse( reinterpret_cast<fn_005e5bd7_class*>( this ) );
}

// HYPOTHESIS: a member of the panel, as 0x005e5430.
// FUNCTION: STARFLEETOP 0x005e5622
void tMetaClientMapPanel::fn_005e5622( nAsyncClientMapProcedures::tRequestLogonInformation** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tRequestLogonInformation( reinterpret_cast<fn_005e5bd7_class*>( this ) );
}

// HYPOTHESIS: a member of the panel, as 0x005e5430.
// FUNCTION: STARFLEETOP 0x005e5686
void tMetaClientMapPanel::fn_005e5686( nAsyncClientMapProcedures::tUpdateFleetIcons** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tUpdateFleetIcons( this );
}

// HYPOTHESIS: a member of the panel, as 0x005e5430.
// FUNCTION: STARFLEETOP 0x005e56ea
void tMetaClientMapPanel::fn_005e56ea( nAsyncClientMapProcedures::tPlayerChange** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tPlayerChange( this );
}

// HYPOTHESIS: a member of the panel, as 0x005e5430.
// FUNCTION: STARFLEETOP 0x005e574e
void tMetaClientMapPanel::fn_005e574e( nAsyncClientMapProcedures::tGetEmpireInfo** out )
{
	tOptex::tGuard guard( &field_dc );
	*out = new nAsyncClientMapProcedures::tGetEmpireInfo( this );
}

// HYPOTHESIS: 0x005e4358 reads the eight words through the first one's address.
// FUNCTION: STARFLEETOP 0x005e57b2
void tMetaClientMapPanel::fn_slot14( long msg, long, long, long, long, long, long, long )
{
	tOptex::tGuard guard( &field_dc );
	fpMetaMapControl->fn_005e4358( &msg );
}
