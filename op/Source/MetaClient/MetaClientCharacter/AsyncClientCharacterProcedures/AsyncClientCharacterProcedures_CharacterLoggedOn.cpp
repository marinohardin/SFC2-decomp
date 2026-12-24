// Unit:      Source/MetaClient/MetaClientCharacter/AsyncClientCharacterProcedures/AsyncClientCharacterProcedures_CharacterLoggedOn.cpp
// Functions: 0x005f0baf to 0x005f0baf, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "Source/MetaClient/MetaClientCharacter/nAsyncClientCharacterProcedures__tCharacterLoggedOn.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 36 and 37.










// The parameter names are from the validate() texts. Not exact: the original stores the two
// members before the vftable, as an initializer list does; the header declares them as padding,
// which no initializer can name, so the body stores them after it.
// FUNCTION: STARFLEETOP 0x005f0baf
nAsyncClientCharacterProcedures::tCharacterLoggedOn::tCharacterLoggedOn( tCharacterLogOnRelayC* pCharacterLogOnRelayC, void* pCharacterLogOnCtlrC )
{
	*(void**)pad44 = pCharacterLogOnCtlrC;
	*(tCharacterLogOnRelayC**)( pad44 + 4 ) = pCharacterLogOnRelayC;
	validate( pCharacterLogOnCtlrC );
	validate( pCharacterLogOnRelayC );
	fn_00718f10( 2, new tMemberCallback<tCharacterLoggedOn,const nDataStore::tBuffer*>( this, fn_005f0c9a ) );
	fn_00719050();
}
