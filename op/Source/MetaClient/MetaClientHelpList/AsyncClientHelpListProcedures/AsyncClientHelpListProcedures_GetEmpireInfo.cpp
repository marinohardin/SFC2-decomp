// Unit:      Source/MetaClient/MetaClientHelpList/AsyncClientHelpListProcedures/AsyncClientHelpListProcedures_GetEmpireInfo.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "Source/MetaClient/MetaClientHelpList/AsyncClientHelpListProcedures/nAsyncClientHelpListProcedures__tGetEmpireInfo.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x0060455c
nAsyncClientHelpListProcedures::tGetEmpireInfo::tGetEmpireInfo( void* relay ) :
	fRelay( relay ),
	field_48( -1 )
{
#line 40
	validate( relay );
#line 22
	fn_00718f10( 2, new tMemberCallback<tGetEmpireInfo, const nDataStore::tBuffer*>( this, fn_00604644 ) );
	fn_00718f10( 3, new tMemberCallback<tGetEmpireInfo, const nDataStore::tBuffer*>( this, fn_00604764 ) );
	fn_00719050();
}
