#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"
#include "Common/MemberCallback.h"
#include "unsorted/fn_005a7e55_owner.h"
#include "unsorted/fn_005c427c_Owner.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005a7d79.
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

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a7c38 _$E22
fn_004bd431_Object g_005a7c38_object;

// FUNCTION: STARFLEETOP 0x005a7c44
tEconomyRelayS::tEconomyRelayS()
	: field_d0( 0 ), field_d4( 1 )
{
	((fn_005c427c_Owner*)&field_d8)->fn_005a8373();
}

// The original enters and leaves the optex at +0xb8 (waiting for a thread still holding it),
// then ends the members at +0x144 and +0xd8 and the tRelay base.
// FUNCTION: STARFLEETOP 0x005a7cad
// FUNCTION: STARFLEETOP 0x005a7cc9
tEconomyRelayS::~tEconomyRelayS()
{
	field_b8.Enter();
	field_b8.Leave();
}

// FUNCTION: STARFLEETOP 0x005a7d33
bool tEconomyRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}

typedef void (tEconomyRelayS::*fn_005a7d79_function)( nSwitch::tAsyncProcedure** result );
typedef tMemberCallback< tEconomyRelayS, nSwitch::tAsyncProcedure** > fn_005a7d79_callback;

// MATCH-ONLY: the casts name the targets as their claims do, on the placeholder class
// fn_005a7e55_owner, and give their argument the base's type.
// FUNCTION: STARFLEETOP 0x005a7d79
void tEconomyRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_0071b620( 0, new fn_005a7d79_callback( this, reinterpret_cast< fn_005a7d79_function >( &fn_005a7e55_owner::fn_005a7e55 ) ) );
	fn_0071b620( 1, new fn_005a7d79_callback( this, reinterpret_cast< fn_005a7d79_function >( &fn_005a7e55_owner::fn_005a7eb9 ) ) );
	fn_0071b620( 2, new fn_005a7d79_callback( this, reinterpret_cast< fn_005a7d79_function >( &fn_005a7e55_owner::fn_005a7f20 ) ) );
	fn_0071b620( 3, new fn_005a7d79_callback( this, reinterpret_cast< fn_005a7d79_function >( &fn_005a7e55_owner::fn_005a7f87 ) ) );
	guard.Leave();
}
