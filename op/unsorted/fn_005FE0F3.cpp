// Unit:      unsorted/fn_005FE0F3.cpp
// Functions: 0x005fe0f3 to 0x005fe0f3, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tPlayerTeleported.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientPlayerProcedures;

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x005fe0d0
void fn_005fe0d0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c39ce8, from mIdentity and the flag stored at +0x41; name unknown.
// FUNCTION: STARFLEETOP 0x005fe0e1
tMatrix g_00c39ce8;

// FUNCTION: STARFLEETOP 0x005fe0f3
nAsyncClientPlayerProcedures::tPlayerTeleported::tPlayerTeleported()
{
	fn_00718f10( 3, new tMemberCallback<tPlayerTeleported,const nDataStore::tBuffer*>( this, fn_005fe1a3 ) );
	fn_00718f10( 4, new tMemberCallback<tPlayerTeleported,const nDataStore::tBuffer*>( this, fn_005fe2f8 ) );
	fn_00719050();
}
