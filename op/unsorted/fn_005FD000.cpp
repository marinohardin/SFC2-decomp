// Unit:      unsorted/fn_005FD000.cpp
// Functions: 0x005fd0ab to 0x005fd0ab, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterMedalsChanged.h"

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
// FUNCTION: STARFLEETOP 0x005fd088
void fn_005fd088()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005fd099
tMatrix g_00c39bc8;

namespace nAsyncClientPlayerProcedures
{

// FUNCTION: STARFLEETOP 0x005fd0ab
tCharacterMedalsChanged::tCharacterMedalsChanged()
{
	fn_00718f10( 8, new tMemberCallback<tCharacterMedalsChanged,const nDataStore::tBuffer*>( this, fn_005fd15b ) );
	fn_00718f10( 9, new tMemberCallback<tCharacterMedalsChanged,const nDataStore::tBuffer*>( this, fn_005fd2b0 ) );
	fn_00719050();
}

}
