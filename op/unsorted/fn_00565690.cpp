// Unit:      unsorted/fn_00565690.cpp
// Functions: 0x00565690 to 0x00565690, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMapProc/AsyncDatabaseProcedure_GetPoliticalTensionMatrix.h"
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

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00565684 _$E17
fn_004bd431_Object g_00565684_object;

// FUNCTION: STARFLEETOP 0x00565690
tAsyncDatabaseProcedure_GetPoliticalTensionMatrix::tAsyncDatabaseProcedure_GetPoliticalTensionMatrix( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x2c, new tMemberCallback<tAsyncDatabaseProcedure_GetPoliticalTensionMatrix,const nDataStore::tBuffer*>( this, fn_0056571c ) );
	fn_00719050();
}
