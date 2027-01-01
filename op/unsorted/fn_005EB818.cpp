#include <string>
#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientMissionProcedures__tClearMissionLists.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005eb802
void fn_005eb802()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005eb857
// FUNCTION: STARFLEETOP 0x005eb84b
// FUNCTION: STARFLEETOP 0x005eb818
std::string g_00c39250 = "MissionRelayNameC";

// HYPOTHESIS: a tMatrix global at 0x00c39208; its name is not known.
// FUNCTION: STARFLEETOP 0x005eb869
tMatrix g_00c39208;

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005eb87b
nAsyncClientMissionProcedures::tClearMissionLists::tClearMissionLists()
{
	fn_00718f10( 5, new tMemberCallback<tClearMissionLists,const nDataStore::tBuffer*>( this, fn_005eb902 ) );
	fn_00719050();
}
