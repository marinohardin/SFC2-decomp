// Unit:      unsorted/fn_005FCC32.cpp
// Functions: 0x005fcc32 to 0x005fcc32, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterChange.h"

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

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005fcc0f
void fn_005fcc0f()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005fcc20
tMatrix g_00c39b80;

// FUNCTION: STARFLEETOP 0x005fcc32
nAsyncClientPlayerProcedures::tCharacterChange::tCharacterChange()
{
	fn_00718f10( 2, new tMemberCallback<tCharacterChange,const nDataStore::tBuffer*>( this, fn_005fcce2 ) );
	fn_00718f10( 3, new tMemberCallback<tCharacterChange,const nDataStore::tBuffer*>( this, fn_005fce42 ) );
	fn_00719050();
}
