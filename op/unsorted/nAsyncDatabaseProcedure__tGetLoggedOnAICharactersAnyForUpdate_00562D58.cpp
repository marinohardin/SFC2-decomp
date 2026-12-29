// Unit:      unsorted/nAsyncDatabaseProcedure__tGetLoggedOnAICharactersAnyForUpdate_00562D58.cpp
// Functions: 0x00562d58 to 0x00562d58, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tGetLoggedOnAICharactersAnyForUpdate.h"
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

// FUNCTION: STARFLEETOP 0x00562d58
tGetLoggedOnAICharactersAnyForUpdate::tGetLoggedOnAICharactersAnyForUpdate( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x1b, new tMemberCallback<tGetLoggedOnAICharactersAnyForUpdate,const nDataStore::tBuffer*>( this, fn_00562de4 ) );
	fn_00719050();
}
