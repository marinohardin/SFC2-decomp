// Unit:      unsorted/fn_005CF748.cpp
// Functions: 0x005cf748 to 0x005cf748, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncSecurityProcedures__tDisconnectAuthenticatedClient.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cf73c
void fn_005cf73c()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cf748
nAsyncSecurityProcedures::tDisconnectAuthenticatedClient::tDisconnectAuthenticatedClient( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 4, new tMemberCallback<tDisconnectAuthenticatedClient,const nDataStore::tBuffer*>( this, fn_005cf7d7 ) );
	fn_00719050();
}
