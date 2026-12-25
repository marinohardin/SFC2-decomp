// Unit:      Source/MetaClient/MetaClientCharacter/AsyncClientCharacterProcedures/AsyncClientCharacterProcedures_CharacterCreated.cpp
// Functions: 0x005f0969 to 0x005f0969, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientCharacterProcedures__tCharacterCreated.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 36.












// The name of the second parameter is from the validate() text.
// FUNCTION: STARFLEETOP 0x005f0969
nAsyncClientCharacterProcedures::tCharacterCreated::tCharacterCreated( tCharacterLogOnRelayC* relay, void* ctlr ) :
	field_44( ctlr ),
	field_48( relay )
{
	validate( ctlr );
	fn_00718f10( 3, new tMemberCallback<tCharacterCreated,const nDataStore::tBuffer*>( this, fn_005f0a2a ) );
	fn_00719050();
}
