// Unit:      unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseProcedure_UpdateMetaMapHex_00566CFE.cpp
// Functions: 0x00566cfe to 0x00566cfe, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMapProc/AsyncDatabaseProcedure_UpdateMetaMapHex.h"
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

// FUNCTION: STARFLEETOP 0x00566cfe
tAsyncDatabaseProcedure_UpdateMetaMapHex::tAsyncDatabaseProcedure_UpdateMetaMapHex( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x2b, new tMemberCallback<tAsyncDatabaseProcedure_UpdateMetaMapHex,const nDataStore::tBuffer*>( this, fn_00566d8a ) );
	fn_00719050();
}
