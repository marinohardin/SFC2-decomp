// Unit:      unsorted/tNewsRelayS.cpp
// Functions: 0x005a5deb to 0x005a5ed4, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"
#include "Common/MemberCallback.h"
#include "unsorted/fn_005a5fb0_owner.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005a5ed4.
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

// Name from the exe's RTTI.
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b3a9c.
class tNewsRelayS : public tRelay
{
public:

	virtual ~tNewsRelayS();					// STARFLEETOP 0x005a5e07
	// Slot 3 (0x005a5e8e): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// Slot 4 (0x005a5ed4).
	virtual void	fn_slot4( void );
	// HYPOTHESIS: the members fn_slot4 binds its callbacks to, typed like the other relays'. The
	// fourth, 0x005a5fb0, is claimed on fn_005a5fb0_owner.
	void fn_005a60e9( nSwitch::tAsyncProcedure** result );
	void fn_005a6014( nSwitch::tAsyncProcedure** result );
	void fn_005a6080( nSwitch::tAsyncProcedure** result );

protected:
	// +0xd0: the destructor deletes it through slot 0 under the optex.
	// HYPOTHESIS: a tObject. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d0;
	// +0xd4: the destructor ends it with the empty body at 0x005d80e0, so the class is at least
	// 0xd8 bytes, not the 0xd4 of the class recovery.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_d4;
};
typedef char tNewsRelayS_size_is_0xd8[sizeof(tNewsRelayS) == 0xd8 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005a5deb
// FUNCTION: STARFLEETOP 0x005a5e07
tNewsRelayS::~tNewsRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d0;
	field_d0 = NULL;
}

// FUNCTION: STARFLEETOP 0x005a5e8e
bool tNewsRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x005a5ed4
void tNewsRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 1, new tMemberCallback< tNewsRelayS, nSwitch::tAsyncProcedure** >( this, fn_005a60e9 ) );
	// MATCH-ONLY: the cast names 0x005a5fb0 by the symbol of its claim.
	fn_0071b620( 0, new tMemberCallback< tNewsRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast<void (tNewsRelayS::*)( nSwitch::tAsyncProcedure** )>( &fn_005a5fb0_owner::fn_005a5fb0 ) ) );
	fn_0071b620( 3, new tMemberCallback< tNewsRelayS, nSwitch::tAsyncProcedure** >( this, fn_005a6014 ) );
	fn_0071b620( 2, new tMemberCallback< tNewsRelayS, nSwitch::tAsyncProcedure** >( this, fn_005a6080 ) );
	guard.Leave();
}
