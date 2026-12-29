// Unit:      unsorted/nAsyncClientNewsProcedure__tNewsFlash_005DC821.cpp
// Functions: 0x005dc821 to 0x005dc821, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Source/MetaClient/MetaClientNews/AsyncClientNewsProcedures/nAsyncClientNewsProcedure__tNewsFlash.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005dc821
nAsyncClientNewsProcedure::tNewsFlash::tNewsFlash()
{
	fn_00718f10( 3, new tMemberCallback<tNewsFlash,const nDataStore::tBuffer*>( this, fn_005dc8a8 ) );
	fn_00719050();
}
