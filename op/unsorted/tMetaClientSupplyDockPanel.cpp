// Unit:      unsorted/tMetaClientSupplyDockPanel.cpp
// Functions: 0x005f4f4f to 0x005f5848, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"
#include "unsorted/tMetaClientSupplyDockPanel.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}


#include "Common/MemberCallback.h"

// The callback constructor is inlined at all four registrations in slot 4.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>(
	tnMemberClass* pMemberClass, iMemberFunction pMemberFunction )
	: fpMemberClass( pMemberClass ), fpMemberFunction( pMemberFunction )
{
}

#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_0092deb4.h"

// MATCH-ONLY: the SDK destructor, with throw() for the unwind states of
// the access pointer in slot 3, as in tMetaClientShipPanel.cpp.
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

// MATCH-ONLY: name the folded Done and operator* at 0x005f4352 and
// 0x00604259 with the same specializations as the ship panel.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// FUNCTION: STARFLEETOP 0x005f5155
bool tMetaClientSupplyDockPanel::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	{
		nDatabase::tID id = ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba();
		tNotifierAgent agent;
		agent.fn_005cc58a( *(const nSwitch::tUniqueName*)fn_slot8(), 4, id );
		agent.fn_005cc5ff( *(const nSwitch::tUniqueName*)fn_slot8(), 5, id );
	}
	guard.Leave();
	return true;
}

// FUNCTION: STARFLEETOP 0x005f5222
void tMetaClientSupplyDockPanel::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 2, new tMemberCallback< tMetaClientSupplyDockPanel, nSwitch::tAsyncProcedure** >( this, fn_005f5336 ) );
	fn_0071b620( 3, new tMemberCallback< tMetaClientSupplyDockPanel, nSwitch::tAsyncProcedure** >( this, fn_005f539a ) );
	fn_0071b620( 4, new tMemberCallback< tMetaClientSupplyDockPanel, nSwitch::tAsyncProcedure** >( this, fn_005f53fe ) );
	fn_0071b620( 5, new tMemberCallback< tMetaClientSupplyDockPanel, nSwitch::tAsyncProcedure** >( this, fn_005f5462 ) );
	guard.Leave();
}

struct fn_0060810e_entry;

// HYPOTHESIS: the global optex of unsorted/fn_005F49D4.cpp guards the table below and its byte
// size; the original's names are not known.
extern tOptex g_00c39900;
extern fn_0060810e_entry g_00878978;
extern int g_00878b10;

// FUNCTION: STARFLEETOP 0x005f52fb
fn_0060810e_entry* fn_005f52fb()
{
	tOptex::tGuard guard( &g_00c39900 );

	return &g_00878978;
}

// FUNCTION: STARFLEETOP 0x005f5316
int fn_005f5316()
{
	tOptex::tGuard guard( &g_00c39900 );

	return g_00878b10;
}

// MATCH-ONLY: the callbacks have no unwind-state change before Leave.
// As in fn_005F2000.cpp, make the SDK inline body and throw() visible here.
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

#include "unsorted/nAsyncClientSupplyDockProcedures__tRepairShipsResponse.h"

// FUNCTION: STARFLEETOP 0x005f5336
void tMetaClientSupplyDockPanel::fn_005f5336( nSwitch::tAsyncProcedure** procedure )
{
	tOptex::tGuard guard( &field_b8 );
	*procedure = new nAsyncClientSupplyDockProcedures::tRepairShipsResponse( this );
}

#include "unsorted/nAsyncClientSupplyDockProcedures__tUpdateStoresResponse.h"

// FUNCTION: STARFLEETOP 0x005f539a
void tMetaClientSupplyDockPanel::fn_005f539a( nSwitch::tAsyncProcedure** procedure )
{
	tOptex::tGuard guard( &field_b8 );
	*procedure = new nAsyncClientSupplyDockProcedures::tUpdateStoresResponse( this );
}

#include "unsorted/nAsyncClientSupplyDockProcedures__tCharacterChanged.h"

// FUNCTION: STARFLEETOP 0x005f53fe
void tMetaClientSupplyDockPanel::fn_005f53fe( nSwitch::tAsyncProcedure** procedure )
{
	tOptex::tGuard guard( &field_b8 );
	*procedure = new nAsyncClientSupplyDockProcedures::tCharacterChanged( this );
}

#include "unsorted/nAsyncClientSupplyDockProcedures__tCharacterShipsChanged.h"

// FUNCTION: STARFLEETOP 0x005f5462
void tMetaClientSupplyDockPanel::fn_005f5462( nSwitch::tAsyncProcedure** procedure )
{
	tOptex::tGuard guard( &field_b8 );
	*procedure = new nAsyncClientSupplyDockProcedures::tCharacterShipsChanged( this );
}

#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_0060a54d_class.h"

// HYPOTHESIS: the name pointer at 0x00878970, initially pointing to "Spacedock".
extern const char* g_00878970;

// FUNCTION: STARFLEETOP 0x005f5594
void tMetaClientSupplyDockPanel::fn_slot19( void )
{
	tOptex::tGuard guard( &field_b8 );
	field_d8.fn_004d290d();
	fn_004d32c4( g_00878970 );
	fn_00607d61()->fn_0060a672();
	guard.Leave();
}
