// Unit:      unsorted/nAsyncDatabaseProcedure__tGetNumLoggedOnCharacters_0056377C.cpp
// Functions: 0x0056377c to 0x0056377c, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tGetNumLoggedOnCharacters.h"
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

// FUNCTION: STARFLEETOP 0x0056377c
tGetNumLoggedOnCharacters::tGetNumLoggedOnCharacters( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x1a, new tMemberCallback<tGetNumLoggedOnCharacters,const nDataStore::tBuffer*>( this, fn_00563808 ) );
	fn_00719050();
}
