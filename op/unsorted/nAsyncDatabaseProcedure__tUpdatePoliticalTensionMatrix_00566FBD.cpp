// Unit:      unsorted/nAsyncDatabaseProcedure__tUpdatePoliticalTensionMatrix_00566FBD.cpp
// Functions: 0x00566fbd to 0x00566fbd, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tUpdatePoliticalTensionMatrix.h"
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

// FUNCTION: STARFLEETOP 0x00566fbd
tUpdatePoliticalTensionMatrix::tUpdatePoliticalTensionMatrix( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x2e, new tMemberCallback<tUpdatePoliticalTensionMatrix,const nDataStore::tBuffer*>( this, fn_00567049 ) );
	fn_00719050();
}
