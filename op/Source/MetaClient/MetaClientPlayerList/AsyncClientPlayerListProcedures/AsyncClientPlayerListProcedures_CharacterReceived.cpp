// Unit:      Source/MetaClient/MetaClientPlayerList/AsyncClientPlayerListProcedures/AsyncClientPlayerListProcedures_CharacterReceived.cpp
// Functions: 0x00601d69 to 0x00601d69, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterReceived.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 37.















// FUNCTION: STARFLEETOP 0x00601d69
nAsyncClientPlayerListProcedures::tCharacterReceived::tCharacterReceived( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 4, new tMemberCallback<tCharacterReceived,const nDataStore::tBuffer*>( this, fn_00601e24 ) );
	fn_00719050();
}
