// Unit:      unsorted/fn_005FDA5F.cpp
// Functions: 0x005fda5f to 0x005fda5f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tGetSupplyDockInfo.h"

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
// FUNCTION: STARFLEETOP 0x005fda3c
void fn_005fda3c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c39ca0, from mIdentity and the flag stored at +0x41; name unknown.
// FUNCTION: STARFLEETOP 0x005fda4d
tMatrix g_00c39ca0;

// FUNCTION: STARFLEETOP 0x005fda5f
nAsyncClientPlayerProcedures::tGetSupplyDockInfo::tGetSupplyDockInfo()
{
	fn_00718f10( 4, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_005fdb0f ) );
	fn_00718f10( 5, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_005fdc04 ) );
	fn_00719050();
}
