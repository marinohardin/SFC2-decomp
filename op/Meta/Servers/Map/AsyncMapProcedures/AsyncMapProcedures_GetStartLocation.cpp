// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_GetStartLocation.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nAsyncMapProcedures__tGetStartLocation.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005ac897
nAsyncMapProcedures::tGetStartLocation::tGetStartLocation( void* ctlr ) :
	fCtlr( ctlr )
{
#line 33
	validate( ctlr );
#line 21
	fn_00718f10( 9, new tMemberCallback<tGetStartLocation, const nDataStore::tBuffer*>( this, fn_005ac952 ) );
	fn_00719050();
}
