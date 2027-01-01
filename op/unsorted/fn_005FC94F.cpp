// Unit:      unsorted/fn_005FC94F.cpp
// Functions: 0x005fc94f to 0x005fc94f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Common/MemberCallback.h"
#include "Tiger/tvectormath.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterBidsChanged.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005fc92c
void fn_005fc92c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005fc93d
tMatrix g_00c39b38;

namespace nAsyncClientPlayerProcedures
{

// FUNCTION: STARFLEETOP 0x005fc94f
tCharacterBidsChanged::tCharacterBidsChanged()
{
	fn_00718f10( 6, new tMemberCallback<tCharacterBidsChanged,const nDataStore::tBuffer*>( this, fn_005fc9ff ) );
	fn_00718f10( 7, new tMemberCallback<tCharacterBidsChanged,const nDataStore::tBuffer*>( this, fn_005fcb54 ) );
	fn_00719050();
}

}
