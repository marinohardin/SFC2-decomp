#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "Source/MetaClient/MetaClientNews/AsyncClientNewsProcedures/nAsyncClientNewsProcedure__tGetNewsResponse.h"
// The class is in nAsyncClientNewsProcedure__tGetNewsResponse.h; empty lines keep the line
// numbers.
















template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientNewsProcedure;

// FUNCTION: STARFLEETOP 0x005dc698
nAsyncClientNewsProcedure::tGetNewsResponse::tGetNewsResponse( tMetaClientNewsCtlrC* ctlr ) :
	fCtlr( ctlr )
{
	validate( ctlr );
	fn_00718f10( 2, new tMemberCallback<tGetNewsResponse, const nDataStore::tBuffer*>( this, fn_005dc753 ) );
	fn_00719050();
}
