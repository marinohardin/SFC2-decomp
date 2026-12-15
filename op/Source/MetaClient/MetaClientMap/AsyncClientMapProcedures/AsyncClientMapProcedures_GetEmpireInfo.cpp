#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tGetEmpireInfo.h"
// The class is in nAsyncClientMapProcedures__tGetEmpireInfo.h; empty lines keep the line numbers.



















template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientMapProcedures;


// FUNCTION: STARFLEETOP 0x005df72e
nAsyncClientMapProcedures::tGetEmpireInfo::tGetEmpireInfo( void* relay ) :
	fRelay( relay ),
	field_48( -1 )
{
	validate( relay );
	fn_00718f10( 8, new tMemberCallback<tGetEmpireInfo, const nDataStore::tBuffer*>( this, fn_005df816 ) );
	fn_00718f10( 9, new tMemberCallback<tGetEmpireInfo, const nDataStore::tBuffer*>( this, fn_005df925 ) );
	fn_00719050();
}
