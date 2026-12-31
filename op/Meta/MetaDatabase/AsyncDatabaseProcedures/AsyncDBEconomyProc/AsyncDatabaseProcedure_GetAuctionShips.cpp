// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBEconomyProc/AsyncDatabaseProcedure_GetAuctionShips.cpp
// Functions: 0x0056ad6c to 0x0056ad6c, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreBuffer.h"
#include "unsorted/nAsyncDatabaseProcedure__tGetAuctionShips.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"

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

using namespace nAsyncDatabaseProcedure;

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0056ad60 _$E22
fn_004bd431_Object g_0056ad60_object;

// The analysis names this address as the destructor; the body is the constructor.
// FUNCTION: STARFLEETOP 0x0056ad6c
nAsyncDatabaseProcedure::tGetAuctionShips::tGetAuctionShips( tAsyncDatabase* pDB ) :tAsyncDatabaseProcedure( pDB )
{
#line 29
	validate( pDB );
#line 33 "AsyncDatabaseProcedure_GetAuctionShips.cpp"
	fn_00718f10( 0x37, new tMemberCallback<tGetAuctionShips,const nDataStore::tBuffer*>( this, fn_0056ae26 ) );
	fn_00719050();
}
