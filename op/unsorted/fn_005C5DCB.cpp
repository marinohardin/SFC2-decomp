// Unit:      unsorted/fn_005C5DCB.cpp
// Functions: 0x005c5dcb to 0x005c5dcb, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncTimeProcedures__tRSVP.h"
#include "unsorted/fn_005c5e5a_owner.h"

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
// FUNCTION: STARFLEETOP 0x005c5dbf
void fn_005c5dbf()
{
	atexit( fn_004bd431 );
}

// MATCH-ONLY: the cast reaches the callback under the name its own unit claims it with.
// FUNCTION: STARFLEETOP 0x005c5dcb
nAsyncTimeProcedures::tRSVP::tRSVP( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 5, new tMemberCallback<tRSVP,const nDataStore::tBuffer*>( this, (void (tRSVP::*)( const nDataStore::tBuffer* ))&fn_005c5e5a_owner::fn_005c5e5a ) );
	fn_00719050();
}
