// Unit:      unsorted/fn_005CF50A.cpp
// Functions: 0x005cf50a to 0x005cf50a, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncSecurityProcedures__tChallengeClient.h"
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

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cf4fe
void fn_005cf4fe()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cf50a
nAsyncSecurityProcedures::tChallengeClient::tChallengeClient( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 3, new tMemberCallback<tChallengeClient,const nDataStore::tBuffer*>( this, fn_005cf599 ) );
	fn_00719050();
}
