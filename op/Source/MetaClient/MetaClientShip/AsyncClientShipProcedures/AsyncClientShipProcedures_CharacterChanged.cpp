// Unit:      Source/MetaClient/MetaClientShip/AsyncClientShipProcedures/AsyncClientShipProcedures_CharacterChanged.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientShipProcedures__tCharacterChanged.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientShipProcedures;


















// FUNCTION: STARFLEETOP 0x005f19cb
nAsyncClientShipProcedures::tCharacterChanged::tCharacterChanged( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 5, new tMemberCallback<tCharacterChanged, const nDataStore::tBuffer*>( this, fn_005f1a86 ) );
	fn_00719050();
}
