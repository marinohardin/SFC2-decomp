// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBEconomyProc/AsyncDatabaseProcedure_CloseBids.cpp
// Functions: 0x0056a91b to 0x0056a91b, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreBuffer.h"
#include "unsorted/nAsyncDatabaseProcedure__tCloseBids.h"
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
// FUNCTION: STARFLEETOP 0x0056a90f _$E22
fn_004bd431_Object g_0056a90f_object;

// The analysis names this address as the destructor; the body is the constructor.
// FUNCTION: STARFLEETOP 0x0056a91b
nAsyncDatabaseProcedure::tCloseBids::tCloseBids( tAsyncDatabase* pDB ) :tAsyncDatabaseProcedure( pDB )
{
#line 31
	validate( pDB );
#line 33 "AsyncDatabaseProcedure_CloseBids.cpp"
	fn_00718f10( 0x39, new tMemberCallback<tCloseBids,const nDataStore::tBuffer*>( this, fn_0056a9d5 ) );
	fn_00719050();
}
