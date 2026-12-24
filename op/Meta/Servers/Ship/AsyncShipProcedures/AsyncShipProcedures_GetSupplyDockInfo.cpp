// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_GetSupplyDockInfo.cpp
// Functions: 0x00587af1 to 0x00587d2d, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tGetSupplyDockInfo.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// The empty lines keep the validate below on the original's line 32.






// FUNCTION: STARFLEETOP 0x00587af1
nAsyncShipProcedures::tGetSupplyDockInfo::tGetSupplyDockInfo( void* relay ) : field_44( relay )
{
	validate( relay );
	fn_00718f10( 5, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_00587c36 ) );
	fn_00718f10( 6, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_00587d2d ) );
	fn_00718f10( 7, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_00587eac ) );
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x00587bfb
nAsyncShipProcedures::tGetSupplyDockInfo::~tGetSupplyDockInfo()
{
}
