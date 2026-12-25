// Unit:      unsorted/tMissionMatcherRelayS.cpp
// Functions: 0x005861fe to 0x00586301, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/DataHandler.h"
#include "unsorted/fn_0058642c_owner.h"

namespace nSwitch { class tAsyncProcedure; }

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/tMissionMatcherRelayS.h"
// The class is in unsorted/tMissionMatcherRelayS.h; empty lines keep the line numbers.
#include "unsorted/tMissionMatcherCtlrS.h"

// MATCH-ONLY: the bodies below were written before the base tRelay was known; these are tRelay's
// names for the two slots and the optex they use.
#define fn_slot11 fn_0071b620
#define fn_slot13 fn_005d3c14
#define f_b8 field_b8




















// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005861fe
// FUNCTION: STARFLEETOP 0x0058621a
tMissionMatcherRelayS::~tMissionMatcherRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	if( field_d0 )
	{
		delete field_d0;
		field_d0 = NULL;
	}
}

// FUNCTION: STARFLEETOP 0x0058629d
bool tMissionMatcherRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &f_b8 );

	fn_slot13();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x005862e3
void tMissionMatcherRelayS::fn_005862e3()
{
	fn_slot7();
}

// HYPOTHESIS: the methods registered below belong to this class. They are declared on
// fn_0058642c_owner, whose optex is at the same +0xb8, each with the type of the procedure it
// builds, so each is cast to the callback's member type.
typedef tMemberCallback<tMissionMatcherRelayS,nSwitch::tAsyncProcedure**> tMissionMatcherRelayS_callback;
typedef void (tMissionMatcherRelayS::*tMissionMatcherRelayS_member)( nSwitch::tAsyncProcedure** result );

// FUNCTION: STARFLEETOP 0x00586301
void tMissionMatcherRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &f_b8 );

	fn_slot11( 1, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_00586496 ) ) );
	fn_slot11( 0, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_0058642c ) ) );
	fn_slot11( 2, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_00586503 ) ) );
	fn_slot11( 3, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_00586570 ) ) );
	fn_slot11( 4, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_005865dd ) ) );
	fn_slot11( 5, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_0058664a ) ) );
	guard.Leave();
}
