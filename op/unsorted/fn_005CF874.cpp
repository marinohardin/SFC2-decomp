// Unit:      unsorted/fn_005CF874.cpp
// Functions: 0x005cf874 to 0x005cf874, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncSecurityProcedures__tInitialize.h"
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
// FUNCTION: STARFLEETOP 0x005cf868
void fn_005cf868()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cf874
nAsyncSecurityProcedures::tInitialize::tInitialize( fn_005cf925_class* pMyRelay, void* param_2 ) :
	fpMyRelay( pMyRelay ),
	field_48( param_2 )
{
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005cf909 ) );
	fn_00719050();
}
