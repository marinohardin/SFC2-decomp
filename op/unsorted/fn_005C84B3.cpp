// Unit:      unsorted/fn_005C84B3.cpp
// Functions: 0x005c84b3 to 0x005c84b3, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncChatProcedures__tRequestChatChannels.h"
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

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c84a7
void fn_005c84a7()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005c84b3
nAsyncChatProcedures::tRequestChatChannels::tRequestChatChannels( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 2, new tMemberCallback<tRequestChatChannels,const nDataStore::tBuffer*>( this, fn_005c8542 ) );
	fn_00719050();
}
