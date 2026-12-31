// Unit:      unsorted/fn_005CF967.cpp
// Functions: 0x005cf967 to 0x005cf967, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncSecurityProcedures__tVerifyClient.h"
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
// FUNCTION: STARFLEETOP 0x005cf95b
void fn_005cf95b()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cf967
nAsyncSecurityProcedures::tVerifyClient::tVerifyClient( void* param_1 ) :
	field_44( param_1 ),
	field_5c( false ),
	field_5d( true )
{
	fn_00718f10( 2, new tMemberCallback<tVerifyClient,const nDataStore::tBuffer*>( this, fn_005cfa62 ) );
	fn_00719050();
}
