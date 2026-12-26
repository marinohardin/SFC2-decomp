// Unit:      Source/MetaClient/MetaClientCharacter/CharacterLogOnRelayC.cpp
// Functions: 0x005f132a to 0x005f15a5, 8 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)
#include "unsorted/tRelay.h"
class tCharacterLogOnRelayC;

#include "Source/MetaClient/MetaClientCharacter/nAsyncClientCharacterProcedures__tCharacterLoggedOn.h"
// nAsyncClientCharacterProcedures::tCharacterLoggedOn is in the header above; empty lines keep
// the line numbers.
#include "unsorted/nAsyncClientCharacterProcedures__tCharacterCreated.h"










#include "unsorted/tCharacterLogOnRelayC.h"









#include "Common/MemberCallback.h"
#include "Switch/AsyncProcedure.h"
#include "Common/Exceptions/Validate.h"

// FUNCTION: STARFLEETOP 0x005f132a
tCharacterLogOnRelayC::tCharacterLogOnRelayC( void* ctlr ) :
	field_d0( ctlr )
{
#line 32
	validate( ctlr );
}
#line 45 "CharacterLogOnRelayC.cpp"

// FUNCTION: STARFLEETOP 0x005f1390 ??_GtCharacterLogOnRelayC@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005f13ac ??1tCharacterLogOnRelayC@@UAE@XZ

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005f13b1.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the two functions take their own result types; the original builds one callback
// type for both.
typedef void (tCharacterLogOnRelayC::*fn_005f13b1_function)( nSwitch::tAsyncProcedure** );

// FUNCTION: STARFLEETOP 0x005f13b1
void tCharacterLogOnRelayC::fn_slot4( void )
{
	fn_0071b620( 2, new tMemberCallback< tCharacterLogOnRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005f13b1_function >( &tCharacterLogOnRelayC::fn_005f144d ) ) );
	fn_0071b620( 3, new tMemberCallback< tCharacterLogOnRelayC, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005f13b1_function >( &tCharacterLogOnRelayC::fn_005f1409 ) ) );
}

// FUNCTION: STARFLEETOP 0x005f1409
void tCharacterLogOnRelayC::fn_005f1409( nAsyncClientCharacterProcedures::tCharacterCreated** out )
{
	*out = new nAsyncClientCharacterProcedures::tCharacterCreated( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x005f144d
void tCharacterLogOnRelayC::fn_005f144d( nAsyncClientCharacterProcedures::tCharacterLoggedOn** out )
{
	*out = new nAsyncClientCharacterProcedures::tCharacterLoggedOn( this, field_d0 );
}

#include "Switch/Switch.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Sends the character server a character request, under the relay's lock.
// HYPOTHESIS: the member at +0xcc is the switch, as in tMetaClientPlayerListPanel (0x00602e18).
// MATCH-ONLY: validate() written out: its text names tAddressMgr::Instance(), and 0x005d27f1 is
// claimed as the free function fn_005d27f1.
// FUNCTION: STARFLEETOP 0x005f1491
void tCharacterLogOnRelayC::fn_005f1491( const std::string& a1, const std::string& a2, const std::string& a3, const std::string& a4 )
{
	tOptex::tGuard guard( &field_b8 );

	nStoredProcedureArguments::tCharacterRequest request( fMyAddress, 2, a1, a2, a3, a4 );
	if( !( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress() )
	{
#line 100
		nException::tValidationFailed failed( "tAddressMgr::Instance()->GetCharacterRelayAddress()", __FILE__, __LINE__ );
		failed.ReportException();
	}
	( (nSwitch::tSwitch*)field_cc )->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress(), 2, &request );
}
#line 114 "CharacterLogOnRelayC.cpp"

// Sends the character server the request that carries a number for its last value, under the
// relay's lock.
// MATCH-ONLY: validate() written out, as in 0x005f1491.
// FUNCTION: STARFLEETOP 0x005f15a5
void tCharacterLogOnRelayC::fn_005f15a5( const std::string& a1, const std::string& a2, const std::string& a3, int a4 )
{
	tOptex::tGuard guard( &field_b8 );
	fn_slot7();
	{
		nStoredProcedureArguments::tCharacterRequest request( fMyAddress, 3, a1, a2, a3, a4, false );
		if( !( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress() )
		{
#line 145
			nException::tValidationFailed failed( "tAddressMgr::Instance()->GetCharacterRelayAddress()", __FILE__, __LINE__ );
			failed.ReportException();
		}
		( (nSwitch::tSwitch*)field_cc )->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress(), 3, &request );
	}
	guard.Leave();
}
#line 136 "CharacterLogOnRelayC.cpp"
