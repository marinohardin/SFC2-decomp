// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_GetEmpireStatus.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nAsyncMapProcedures__tGetEmpireStatus.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005aba18
nAsyncMapProcedures::tGetEmpireStatus::tGetEmpireStatus( void* control ) :
	fControl( control )
{
#line 35
	validate( control );
#line 21
	fn_00718f10( 0x1a, new tMemberCallback<tGetEmpireStatus, const nDataStore::tBuffer*>( this, fn_005abad3 ) );
	fn_00719050();
}
