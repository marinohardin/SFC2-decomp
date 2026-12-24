// Unit:      unsorted/tChatRelayS.cpp
// Functions: 0x005cae66 to 0x005cafe2, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"
#include "unsorted/tNotifierAgent.h"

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

// Name from the exe's RTTI.
// Base tRelay from the RTTI hierarchy; the vtable is at 0x007b4554.
class tChatRelayS : public tRelay
{
public:

	virtual ~tChatRelayS();					// STARFLEETOP 0x005cae82
	// Slot 3 (0x005cafe2).
	virtual bool	fn_slot3( void );
	// Slot 4 (0x005caf09).
	virtual void	fn_slot4( void );

	// Stored in callbacks by slot 4.
	void fn_005cb053( nSwitch::tAsyncProcedure** procedure );
	void fn_005cb0bd( nSwitch::tAsyncProcedure** procedure );
	void fn_005cb126( nSwitch::tAsyncProcedure** procedure );
	void fn_005cb18f( nSwitch::tAsyncProcedure** procedure );

protected:
	// +0xd0: deleted through slot 0 under the optex.
	// HYPOTHESIS: a tObject. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d0;
	// +0xd4: ended by the empty body at 0x005d80e0.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_d4;
};

// FUNCTION: STARFLEETOP 0x005cae66
// FUNCTION: STARFLEETOP 0x005cae82
tChatRelayS::~tChatRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d0;
	field_d0 = NULL;
}

// FUNCTION: STARFLEETOP 0x005caf09
void tChatRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 0, new tMemberCallback< tChatRelayS, nSwitch::tAsyncProcedure** >( this, fn_005cb053 ) );
	fn_0071b620( 2, new tMemberCallback< tChatRelayS, nSwitch::tAsyncProcedure** >( this, fn_005cb0bd ) );
	fn_0071b620( 4, new tMemberCallback< tChatRelayS, nSwitch::tAsyncProcedure** >( this, fn_005cb126 ) );
	fn_0071b620( 5, new tMemberCallback< tChatRelayS, nSwitch::tAsyncProcedure** >( this, fn_005cb18f ) );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005cafe2
bool tChatRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	{
		tNotifierAgent agent;
		agent.fn_005cc106( *(const nSwitch::tUniqueName*)fn_slot8(), 5 );
		fn_005d3c14();
	}
	guard.Leave();
	return false;
}
