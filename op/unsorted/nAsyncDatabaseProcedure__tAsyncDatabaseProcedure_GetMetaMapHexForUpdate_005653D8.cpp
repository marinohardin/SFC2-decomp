// Unit:      unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseProcedure_GetMetaMapHexForUpdate_005653D8.cpp
// Functions: 0x005653d8 to 0x005653d8, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMapProc/AsyncDatabaseProcedure_GetMetaMapHexForUpdate.h"
#include "Common/MemberCallback.h"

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

// FUNCTION: STARFLEETOP 0x005653d8
tAsyncDatabaseProcedure_GetMetaMapHexForUpdate::tAsyncDatabaseProcedure_GetMetaMapHexForUpdate( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x2a, new tMemberCallback<tAsyncDatabaseProcedure_GetMetaMapHexForUpdate,const nDataStore::tBuffer*>( this, fn_00565464 ) );
	fn_00719050();
}
