// Unit:      Source/MetaClient/MetaClientSupplyDock/AsyncClientSDProcedures/AsyncClientSDProcedures_ShipsChanged.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientSupplyDockProcedures__tCharacterShipsChanged.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientSupplyDockProcedures;


















// FUNCTION: STARFLEETOP 0x005f476c
nAsyncClientSupplyDockProcedures::tCharacterShipsChanged::tCharacterShipsChanged( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 5, new tMemberCallback<tCharacterShipsChanged, const nDataStore::tBuffer*>( this, fn_005f4827 ) );
	fn_00719050();
}
