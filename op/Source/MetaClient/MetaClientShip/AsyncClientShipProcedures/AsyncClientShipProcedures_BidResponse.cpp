// Unit:      Source/MetaClient/MetaClientShip/AsyncClientShipProcedures/AsyncClientShipProcedures_BidResponse.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientShipProcedures__tBidResponse.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientShipProcedures;


















// FUNCTION: STARFLEETOP 0x005f1821
nAsyncClientShipProcedures::tBidResponse::tBidResponse( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 4, new tMemberCallback<tBidResponse, const nDataStore::tBuffer*>( this, fn_005f18dc ) );
	fn_00719050();
}
