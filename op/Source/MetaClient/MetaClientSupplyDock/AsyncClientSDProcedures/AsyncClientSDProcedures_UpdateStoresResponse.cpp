// Unit:      Source/MetaClient/MetaClientSupplyDock/AsyncClientSDProcedures/AsyncClientSDProcedures_UpdateStoresResponse.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientSupplyDockProcedures__tUpdateStoresResponse.h"
#include "unsorted/fn_005f4964_owner.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientSupplyDockProcedures;


















// FUNCTION: STARFLEETOP 0x005f48a9
nAsyncClientSupplyDockProcedures::tUpdateStoresResponse::tUpdateStoresResponse( void* relay ) :
	field_44( relay )
{
	validate( relay );
	// MATCH-ONLY: the callback is claimed on fn_005f4964_owner; the cast names it as the
	// symbol table does.
	fn_00718f10( 3, new tMemberCallback<tUpdateStoresResponse, const nDataStore::tBuffer*>( this, reinterpret_cast<tMemberCallback<tUpdateStoresResponse, const nDataStore::tBuffer*>::iMemberFunction>( &fn_005f4964_owner::fn_005f4964 ) ) );
	fn_00719050();
}
