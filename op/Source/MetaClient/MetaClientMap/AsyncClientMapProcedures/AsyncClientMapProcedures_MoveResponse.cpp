#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
class fn_005e5bd7_class;
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tMoveResponse.h"
// The class is in nAsyncClientMapProcedures__tMoveResponse.h beside this unit; empty lines
// keep the line numbers.















template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientMapProcedures;
// FUNCTION: STARFLEETOP 0x005e028e
nAsyncClientMapProcedures::tMoveResponse::tMoveResponse( fn_005e5bd7_class* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 4, new tMemberCallback<tMoveResponse, const nDataStore::tBuffer*>( this, fn_005e0349 ) );
	fn_00719050();
}
