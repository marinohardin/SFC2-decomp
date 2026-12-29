// Unit:      unsorted/tShipRelayS.cpp
// Functions: 0x0058da61 to 0x0058dbe6, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncDataHandler.h"
#include "unsorted/fn_0058dda5_owner.h"
#include "unsorted/fn_0058e001_owner.h"

// The SDK's template bodies, which Common/MemberCallback.h leaves to the units that instantiate
// them.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// tClientCharacter.cpp.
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

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/tShipRelayS.h"
// The class is in unsorted/tShipRelayS.h; empty lines keep the line numbers.

// MATCH-ONLY: the bodies below were written before the base tRelay was known; these are tRelay's
// names for the slot and the optex they use.
#define fn_slot13 fn_005d3c14
#define m_b8 field_b8













































// FUNCTION: STARFLEETOP 0x0058da61
// FUNCTION: STARFLEETOP 0x0058da82
tShipRelayS::~tShipRelayS()
{
	tOptex::tGuard guard( &m_b8 );

	delete m_d0;
	m_d0 = NULL;
}

// FUNCTION: STARFLEETOP 0x0058db7d
bool tShipRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &m_b8 );

	fn_slot13();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x0058dbc3
int& tShipRelayS::fn_0058dbc3()
{
	tOptex::tGuard guard( &m_b8 );
	return m_160;
}

// MATCH-ONLY: the callbacks' targets are declared on placeholder classes; the casts give them this
// class and the base's argument type.
// FUNCTION: STARFLEETOP 0x0058dbe6
void tShipRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &m_b8 );

	fn_0071b620( 0, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::dc_CreateInitializeProcedure ) ) );
	fn_0071b620( 1, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::dc_CreateTurnBreakProcedure ) ) );
	fn_0071b620( 2, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::dc_CreateCreateShipsProcedure ) ) );
	fn_0071b620( 3, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::dc_CreateGetShipsProcedure ) ) );
	fn_0071b620( 4, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::dc_CreateTradeInShipProcedure ) ) );
	fn_0071b620( 5, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::dc_CreateGetSupplyDockInfoProcedure ) ) );
	fn_0071b620( 6, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058e001_owner::fn_0058e001 ) ) );
	fn_0071b620( 7, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058e001_owner::fn_0058e068 ) ) );
	fn_0071b620( 8, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058e001_owner::fn_0058e0cf ) ) );
	fn_0071b620( 9, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058e001_owner::fn_0058e136 ) ) );
}
