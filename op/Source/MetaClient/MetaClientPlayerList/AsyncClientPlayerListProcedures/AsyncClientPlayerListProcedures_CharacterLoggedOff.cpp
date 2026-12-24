// Unit:      Source/MetaClient/MetaClientPlayerList/AsyncClientPlayerListProcedures/AsyncClientPlayerListProcedures_CharacterLoggedOff.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientPlayerListProcedures;


















// FUNCTION: STARFLEETOP 0x006018c8
nAsyncClientPlayerListProcedures::tCharacterLoggedOff::tCharacterLoggedOff( void* relay ) :
	field_44( (tMetaClientPlayerListPanel*)relay )
{
	validate( relay );
	fn_00718f10( 3, new tMemberCallback<tCharacterLoggedOff, const nDataStore::tBuffer*>( this, fn_00601983 ) );
	fn_00719050();
}
