// Unit:      unsorted/fn_005C874C.cpp
// Functions: 0x005c874c to 0x005c874c, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncChatProcedures__tRequestServerInfo.h"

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
// FUNCTION: STARFLEETOP 0x005c8740
void fn_005c8740()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005c874c
nAsyncChatProcedures::tRequestServerInfo::tRequestServerInfo( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 4, new tMemberCallback<tRequestServerInfo,const nDataStore::tBuffer*>( this, fn_005c87db ) );
	fn_00719050();
}
