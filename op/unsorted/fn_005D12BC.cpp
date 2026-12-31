// Unit:      unsorted/fn_005D12BC.cpp
// Functions: 0x005d12bc to 0x005d12bc, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncInfoProcedures__tInitialize.h"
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
// FUNCTION: STARFLEETOP 0x005d12b0
void fn_005d12b0()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005d12bc
nAsyncInfoProcedures::tInitialize::tInitialize( void* param_1, void* param_2 ) :
	field_44( param_1 ),
	field_48( param_2 )
{
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005d137a ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005d1413 ) );
	fn_00719050();
}
