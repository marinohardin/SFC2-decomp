// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_GetPoliticalTension.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nAsyncMapProcedures__tGetPoliticalTension.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005ac278 _$E17
fn_004bd431_Object g_005ac278_object;

// FUNCTION: STARFLEETOP 0x005ac284
nAsyncMapProcedures::tGetPoliticalTension::tGetPoliticalTension( void* ctlr ) :
	fCtlr( ctlr )
{
#line 34
	validate( ctlr );
#line 21
	fn_00718f10( 0x12, new tMemberCallback<tGetPoliticalTension, const nDataStore::tBuffer*>( this, fn_005ac33f ) );
	fn_00719050();
}
