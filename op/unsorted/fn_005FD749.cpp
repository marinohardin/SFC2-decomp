// Unit:      unsorted/fn_005FD749.cpp
// Functions: 0x005fd749 to 0x005fd749, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterRankChanged.h"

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
// FUNCTION: STARFLEETOP 0x005fd726
void fn_005fd726()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005fd737
tMatrix g_00c39c58;

namespace nAsyncClientPlayerProcedures
{

// FUNCTION: STARFLEETOP 0x005fd749
tCharacterRankChanged::tCharacterRankChanged()
{
	fn_00718f10( 7, new tMemberCallback<tCharacterRankChanged,const nDataStore::tBuffer*>( this, fn_005fd7f9 ) );
	fn_00718f10( 8, new tMemberCallback<tCharacterRankChanged,const nDataStore::tBuffer*>( this, fn_005fd94e ) );
	fn_00719050();
}

}
