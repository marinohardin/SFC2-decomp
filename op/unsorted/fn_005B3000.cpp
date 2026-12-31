// Unit:      unsorted/fn_005B3000.cpp
// Functions: 0x005b3286 to 0x005b3286, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tRequestMapSize.h"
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
// FUNCTION: STARFLEETOP 0x005b327a
void fn_005b327a()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005b3286
nAsyncMapProcedures::tRequestMapSize::tRequestMapSize( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 2, new tMemberCallback<tRequestMapSize,const nDataStore::tBuffer*>( this, fn_005b3369 ) );
	fn_00719050();
}
