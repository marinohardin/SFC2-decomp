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

// The members' types, as unsorted/fn_0058d7fa_owner.h declares them.
#include "unsorted/fn_0058d7fa_owner.h"

// MATCH-ONLY: the bodies below were written before the base tRelay was known; these are tRelay's
// names for the slot and the optex they use.
#define fn_slot13 fn_005d3c14
#define m_b8 field_b8

// MATCH-ONLY: the settings at +0x160, which 0x0058dbc3 answers as an int& (the type it was
// written with).
struct fn_0058dbc3_settings
{
	operator int&() { return *reinterpret_cast<int*>( this ); }

	tShipSettings	m_00;
};

// HYPOTHESIS: the pointer at +0xd0 is a wrapper with an inline delete: the destructor holds the
// member's address in a register while it deletes. The class is not recovered.
template< class T >
struct fn_0058da82_pointer
{
	void fn_delete()
	{
		if( m_00 )
		{
			delete m_00;
			m_00 = NULL;
		}
	}

	T*	m_00;
};

// Name from the exe's RTTI (.?AVtShipRelayS@@).
// Base tRelay from the destructor (0x0058da82), which ends in tRelay's.
// HYPOTHESIS: fn_0058d7fa_owner is this class too: the members its constructor fills are the ones
// the destructor ends. Its claimed callers keep that name.
class tShipRelayS : public tRelay
{
public:
	virtual ~tShipRelayS();

	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	int& fn_0058dbc3();

	// 0x0058db7d, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// 0x0058dbe6, in the place of tDataHandler's slot 4.
	virtual void	fn_slot4( void );

	fn_0058da82_pointer<fn_0058b434_owner>	m_d0;
	fn_0042b004_map			m_d4;
	tCurrentTime			m_e8;
	int						m_118;
	fn_005717f7_vector		m_11c;
	fn_005717f7_vector		m_12c;
	fn_005717f7_vector		m_13c;
	fn_005717f7_vector		m_14c;
	fn_005c19a3_Object		m_15c;
	fn_0058dbc3_settings	m_160;
};

typedef char tShipRelayS_size_is_0x18c[ sizeof( tShipRelayS ) == 0x18c ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x0058da61
// FUNCTION: STARFLEETOP 0x0058da82
tShipRelayS::~tShipRelayS()
{
	tOptex::tGuard guard( &m_b8 );

	m_d0.fn_delete();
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
