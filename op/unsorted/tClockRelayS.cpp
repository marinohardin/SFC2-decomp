// Unit:      unsorted/tClockRelayS.cpp
// Functions: 0x005c662f to 0x005c6888, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"
#include "unsorted/fn_005c799e_Object.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_005c6932_owner.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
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

#include "unsorted/tClockRelayS.h"
// The classes are in the header above; empty lines keep the line numbers.

























































// FUNCTION: STARFLEETOP 0x005c662f
// FUNCTION: STARFLEETOP 0x005c664b
tClockRelayS::~tClockRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	if( field_d4 )
	{
		delete field_d4;
		field_d4 = NULL;
	}
	if( field_d8 )
	{
		delete field_d8;
		field_d8 = NULL;
	}
}

// HYPOTHESIS: the methods registered below belong to this class. Four are declared on
// fn_005c6932_owner, whose optex is at the same +0xb8, each with the type of the procedure it
// builds, so each is cast to the callback's member type.
typedef tMemberCallback<tClockRelayS,nSwitch::tAsyncProcedure**> tClockRelayS_callback;
typedef void (tClockRelayS::*tClockRelayS_member)( nSwitch::tAsyncProcedure** result );

// FUNCTION: STARFLEETOP 0x005c675d
void tClockRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_0071b620( 0, new tClockRelayS_callback( this, &tClockRelayS::fn_005c68ce ) );
	fn_0071b620( 1, new tClockRelayS_callback( this, &tClockRelayS::fn_005c6996 ) );
	fn_0071b620( 2, new tClockRelayS_callback( this, reinterpret_cast<tClockRelayS_member>( &fn_005c6932_owner::fn_005c69fa ) ) );
	fn_0071b620( 3, new tClockRelayS_callback( this, reinterpret_cast<tClockRelayS_member>( &fn_005c6932_owner::fn_005c6a5e ) ) );
	fn_0071b620( 4, new tClockRelayS_callback( this, reinterpret_cast<tClockRelayS_member>( &fn_005c6932_owner::fn_005c6932 ) ) );
	fn_0071b620( 5, new tClockRelayS_callback( this, reinterpret_cast<tClockRelayS_member>( &fn_005c6932_owner::fn_005c6ac2 ) ) );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005c6888
bool tClockRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
