// Unit:      Source/MetaClient/MetaClientShip/AsyncClientShipProcedures/AsyncClientShipProcedures_GetShipsResponse.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientShipProcedures__tGetShipsResponse.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientShipProcedures;
















// FUNCTION: STARFLEETOP 0x005f1b49
nAsyncClientShipProcedures::tGetShipsResponse::tGetShipsResponse( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 2, new tMemberCallback<tGetShipsResponse, const nDataStore::tBuffer*>( this, fn_005f1c04 ) );
	fn_00719050();
}
