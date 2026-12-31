// Unit:      unsorted/fn_005CB843.cpp
// Functions: 0x005cb843 to 0x005cb843, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncNotifyProcedures__tSparkNotifyEvent.h"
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
// FUNCTION: STARFLEETOP 0x005cb837
void fn_005cb837()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cb843
nAsyncNotifyProcedures::tSparkNotifyEvent::tSparkNotifyEvent( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 3, new tMemberCallback<tSparkNotifyEvent,const nDataStore::tBuffer*>( this, fn_005cb8d2 ) );
	fn_00719050();
}
