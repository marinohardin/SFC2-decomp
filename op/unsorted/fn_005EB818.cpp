#include <string>
#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientMissionProcedures__tClearMissionLists.h"

// FUNCTION: STARFLEETOP 0x005eb857
// FUNCTION: STARFLEETOP 0x005eb84b
// FUNCTION: STARFLEETOP 0x005eb818
std::string g_00c39250 = "MissionRelayNameC";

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
