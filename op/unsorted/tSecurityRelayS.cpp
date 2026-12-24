// Unit:      unsorted/tSecurityRelayS.cpp
// Functions: 0x005d047a to 0x005d05d9, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Object.h"
#include "unsorted/tRelay.h"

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
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b485c.
class tSecurityRelayS : public tRelay
{
public:

	virtual ~tSecurityRelayS();				// STARFLEETOP 0x005d0496
	// Slot 4 (0x005d0500).
	virtual void	fn_slot4( void );
	// Slot 3 (0x005d05d9): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );

	// Stored in callbacks by slot 4.
	void fn_005d061f( nSwitch::tAsyncProcedure** procedure );
	void fn_005d0689( nSwitch::tAsyncProcedure** procedure );
	void fn_005d06f2( nSwitch::tAsyncProcedure** procedure );
	void fn_005d075b( nSwitch::tAsyncProcedure** procedure );

protected:
	// +0xd0: the destructor deletes it through slot 0 of its vtable.
	// HYPOTHESIS: its class is not recovered; tObject stands for "has a virtual destructor".
	tObject*	field_d0;
};
typedef char tSecurityRelayS_size_is_0xd4[sizeof(tSecurityRelayS) == 0xd4 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005d047a
// FUNCTION: STARFLEETOP 0x005d0496
tSecurityRelayS::~tSecurityRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d0;
}

// FUNCTION: STARFLEETOP 0x005d0500
void tSecurityRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 0, new tMemberCallback< tSecurityRelayS, nSwitch::tAsyncProcedure** >( this, fn_005d061f ) );
	fn_0071b620( 2, new tMemberCallback< tSecurityRelayS, nSwitch::tAsyncProcedure** >( this, fn_005d0689 ) );
	fn_0071b620( 3, new tMemberCallback< tSecurityRelayS, nSwitch::tAsyncProcedure** >( this, fn_005d06f2 ) );
	fn_0071b620( 4, new tMemberCallback< tSecurityRelayS, nSwitch::tAsyncProcedure** >( this, fn_005d075b ) );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005d05d9
bool tSecurityRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
