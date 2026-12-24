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
// MATCH-ONLY: the original sets no unwind state before the guard's release; the SDK declares no
// throw().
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

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Name from the exe's RTTI (.?AVtShipRelayS@@).
// HYPOTHESIS: derived from nSwitch::tAsyncDataHandler, through tRelay: the table at 0x007b3344 keeps
// tAsyncDataHandler's slots 5, 11 and 12 and tRelay's slot 13 (0x005d3c14). tRelay's members are
// still written out here, under the names the functions below use.
// The type of what lies at +0x160 is not known; int is a stand-in for it.
class tShipRelayS : public nSwitch::tAsyncDataHandler
{
public:
	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	int& fn_0058dbc3();

	// 0x0058db7d, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// 0x0058dbe6, in the place of tDataHandler's slot 4.
	virtual void	fn_slot4( void );
	// HYPOTHESIS: 0x0058db7d calls the slot at +0x34; its signature is not recovered.
	virtual void	fn_slot13( void );

	tOptex	m_b8;
	char	padcc[0x160 - 0xb8 - sizeof(tOptex)];
	int		m_160;
};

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

	fn_0071b620( 0, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::fn_0058de0c ) ) );
	fn_0071b620( 1, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::fn_0058dda5 ) ) );
	fn_0071b620( 2, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::fn_0058de70 ) ) );
	fn_0071b620( 3, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::fn_0058ded7 ) ) );
	fn_0071b620( 4, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::fn_0058df36 ) ) );
	fn_0071b620( 5, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058dda5_owner::fn_0058df9d ) ) );
	fn_0071b620( 6, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058e001_owner::fn_0058e001 ) ) );
	fn_0071b620( 7, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058e001_owner::fn_0058e068 ) ) );
	fn_0071b620( 8, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058e001_owner::fn_0058e0cf ) ) );
	fn_0071b620( 9, new tMemberCallback<tShipRelayS,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<void (tShipRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_0058e001_owner::fn_0058e136 ) ) );
}
