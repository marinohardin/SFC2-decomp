// Unit:      unsorted/tNotifyRelayS.cpp
// Functions: 0x005ce228 to 0x005ce306, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"
#include "Common/MemberCallback.h"

namespace nSwitch
{
	class tAsyncProcedure;
};

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005ce306.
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
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b4668.
class tNotifyRelayS : public tRelay
{
public:

	virtual ~tNotifyRelayS();				// STARFLEETOP 0x005ce244
	// Slot 3 (0x005ce2c0): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// Slot 4 (0x005ce306).
	virtual void	fn_slot4( void );
	// HYPOTHESIS: the members fn_slot4 binds its callbacks to, typed like the other relays'.
	void fn_005ce491( nSwitch::tAsyncProcedure** result );
	void fn_005ce3bc( nSwitch::tAsyncProcedure** result );
	void fn_005ce428( nSwitch::tAsyncProcedure** result );

protected:
	// +0xd0: deleted through slot 0 under the optex.
	// HYPOTHESIS: a tObject. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d0;
	// +0xd4: ended by the empty body at 0x005d80e0. The class recovery's size of 0xd4 is short
	// of this member.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_d4;
};
typedef char tNotifyRelayS_size_is_0xd8[sizeof(tNotifyRelayS) == 0xd8 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005ce228
// FUNCTION: STARFLEETOP 0x005ce244
tNotifyRelayS::~tNotifyRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d0;
}

// FUNCTION: STARFLEETOP 0x005ce2c0
bool tNotifyRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x005ce306
void tNotifyRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 0, new tMemberCallback< tNotifyRelayS, nSwitch::tAsyncProcedure** >( this, fn_005ce491 ) );
	fn_0071b620( 2, new tMemberCallback< tNotifyRelayS, nSwitch::tAsyncProcedure** >( this, fn_005ce3bc ) );
	fn_0071b620( 3, new tMemberCallback< tNotifyRelayS, nSwitch::tAsyncProcedure** >( this, fn_005ce428 ) );
	guard.Leave();
}
