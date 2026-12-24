// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_CreateShipsProcedure.cpp
// Functions: 0x00587318 to 0x00587318, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tCreateShips.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// The empty lines keep the validate below on the original's line 30.









// FUNCTION: STARFLEETOP 0x00587318
nAsyncShipProcedures::tCreateShips::tCreateShips( void* relay ) : fShipRelayS( relay ), field_48( tAddressMgr::Instance()->fn_005d2d7e() )
{
	validate( fShipRelayS );
	fn_00718f10( 2, new tMemberCallback<tCreateShips,const nDataStore::tBuffer*>( this, fn_00587464 ) );
	fn_00718f10( 3, new tMemberCallback<tCreateShips,const nDataStore::tBuffer*>( this, fn_00587690 ) );
	fn_00719050();
}
