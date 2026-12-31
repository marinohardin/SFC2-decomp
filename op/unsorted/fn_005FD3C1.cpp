// Unit:      unsorted/fn_005FD3C1.cpp
// Functions: 0x005fd3c1 to 0x005fd3c1, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterPrestigeChanged.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005fd39e
void fn_005fd39e()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005fd3af
tMatrix g_00c39c10;

namespace nAsyncClientPlayerProcedures
{

// FUNCTION: STARFLEETOP 0x005fd3c1
tCharacterPrestigeChanged::tCharacterPrestigeChanged()
{
	fn_00718f10( 5, new tMemberCallback<tCharacterPrestigeChanged,const nDataStore::tBuffer*>( this, fn_005fd471 ) );
	fn_00718f10( 6, new tMemberCallback<tCharacterPrestigeChanged,const nDataStore::tBuffer*>( this, fn_005fd5c6 ) );
	fn_00719050();
}

}
