// Unit:      unsorted/fn_005DCA29.cpp
// Functions: 0x005dca29 to 0x005dca29, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncClientNewsProcedures__tInitialize.h"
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

#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005dca1d
void fn_005dca1d()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005dca29
nAsyncClientNewsProcedures::tInitialize::tInitialize( fn_005dcb27_class* pMyRelay, fn_005dd5a9_class* param_2 ) :
	fpMyRelay( pMyRelay ),
	field_48( param_2 )
{
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005dcabe ) );
	fn_00719050();
}
