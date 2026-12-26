// Unit:      unsorted/tCharacterRelayS.cpp
// Functions: 0x0059a51c to 0x0059a668, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"
#include "Common/MemberCallback.h"
#include "unsorted/fn_0059af50_owner_class.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x0059a668.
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

#include "unsorted/tCharacterRelayS.h"
#include "unsorted/tCharacterCtlrS.h"



















// FUNCTION: STARFLEETOP 0x0059a51c
tCharacterRelayS::tCharacterRelayS()
{
	field_d0 = new tCharacterCtlrS( this );
}

// FUNCTION: STARFLEETOP 0x0059a583
// FUNCTION: STARFLEETOP 0x0059a59f
tCharacterRelayS::~tCharacterRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	if( field_d0 )
	{
		delete field_d0;
		field_d0 = NULL;
	}
}

// FUNCTION: STARFLEETOP 0x0059a622
bool tCharacterRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}

typedef void (tCharacterRelayS::*fn_0059a668_function)( nSwitch::tAsyncProcedure** result );

// MATCH-ONLY: the casts name the last ten targets as their claims do, on the placeholder class
// fn_0059af50_owner, and give their argument the base's type.
// FUNCTION: STARFLEETOP 0x0059a668
void tCharacterRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 0, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059a9e2 ) );
	fn_0071b620( 1, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059aa4c ) );
	fn_0071b620( 2, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059aab9 ) );
	fn_0071b620( 3, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059ab26 ) );
	fn_0071b620( 4, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059ab93 ) );
	fn_0071b620( 5, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059ac00 ) );
	fn_0071b620( 6, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059ac6d ) );
	fn_0071b620( 7, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059acd7 ) );
	fn_0071b620( 8, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059ad41 ) );
	fn_0071b620( 9, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059adae ) );
	fn_0071b620( 10, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059ae18 ) );
	fn_0071b620( 11, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, fn_0059ae82 ) );
	fn_0071b620( 12, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059aeec ) ) );
	fn_0071b620( 13, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059af50 ) ) );
	fn_0071b620( 14, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059afaf ) ) );
	fn_0071b620( 15, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059b00e ) ) );
	fn_0071b620( 16, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059b06d ) ) );
	fn_0071b620( 17, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059b0cc ) ) );
	fn_0071b620( 18, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059b12b ) ) );
	fn_0071b620( 19, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059b18a ) ) );
	fn_0071b620( 20, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059b1e9 ) ) );
	fn_0071b620( 21, new tMemberCallback< tCharacterRelayS, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_0059a668_function >( &fn_0059af50_owner::fn_0059b248 ) ) );
	guard.Leave();
}
