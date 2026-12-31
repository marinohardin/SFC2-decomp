// Unit:      unsorted/fn_005632A9.cpp
// Functions: 0x005632a9 to 0x005632a9, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tGetNearbyLoggedOnCharacters.h"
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
// FUNCTION: STARFLEETOP 0x0056329d _$E17
fn_004bd431_Object g_0056329d_object;

// FUNCTION: STARFLEETOP 0x005632a9
tGetNearbyLoggedOnCharacters::tGetNearbyLoggedOnCharacters( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x16, new tMemberCallback<tGetNearbyLoggedOnCharacters,const nDataStore::tBuffer*>( this, fn_00563335 ) );
	fn_00719050();
}
