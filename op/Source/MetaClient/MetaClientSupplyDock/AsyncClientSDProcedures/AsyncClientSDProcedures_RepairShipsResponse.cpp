// Unit:      Source/MetaClient/MetaClientSupplyDock/AsyncClientSDProcedures/AsyncClientSDProcedures_RepairShipsResponse.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientSupplyDockProcedures__tRepairShipsResponse.h"
#include "unsorted/fn_005f4706_owner.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientSupplyDockProcedures;


















// FUNCTION: STARFLEETOP 0x005f464b
nAsyncClientSupplyDockProcedures::tRepairShipsResponse::tRepairShipsResponse( void* relay ) :
	field_44( relay )
{
	validate( relay );
	// MATCH-ONLY: the callback is claimed on fn_005f4706_owner; the cast names it as the
	// symbol table does.
	fn_00718f10( 2, new tMemberCallback<tRepairShipsResponse, const nDataStore::tBuffer*>( this, reinterpret_cast<tMemberCallback<tRepairShipsResponse, const nDataStore::tBuffer*>::iMemberFunction>( &fn_005f4706_owner::fn_005f4706 ) ) );
	fn_00719050();
}
