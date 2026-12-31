// Unit:      unsorted/fn_005CB62E.cpp
// Functions: 0x005cb62e to 0x005cb62e, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncNotifyProcedures__tRegisterForNotify.h"
#include "unsorted/tAddressMgr.h"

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
// FUNCTION: STARFLEETOP 0x005cb622
void fn_005cb622()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cb62e
nAsyncNotifyProcedures::tRegisterForNotify::tRegisterForNotify( void* param_1 ) :
	field_44( (int32)param_1 ),
	field_48( tAddressMgr::Instance()->fn_005d2d7e() )
{
	fn_00718f10( 2, new tMemberCallback<tRegisterForNotify,const nDataStore::tBuffer*>( this, fn_005cb723 ) );
	fn_00719050();
}
