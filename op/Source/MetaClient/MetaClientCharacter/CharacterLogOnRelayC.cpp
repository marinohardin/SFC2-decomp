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
