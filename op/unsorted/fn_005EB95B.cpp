#include <string>
#include "unsorted/nAsyncClientMissionProcedures__tDisplayCampaignEvent.h"
#include "Common/MemberCallback.h"

// FUNCTION: STARFLEETOP 0x005eb99a
// FUNCTION: STARFLEETOP 0x005eb98e
// FUNCTION: STARFLEETOP 0x005eb95b
std::string g_00c392a8 = "MissionRelayNameC";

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

// FUNCTION: STARFLEETOP 0x005eb9be
nAsyncClientMissionProcedures::tDisplayCampaignEvent::tDisplayCampaignEvent( void* param_1, void* param_2 ) :
	field_44( param_1 ),
	field_48( param_2 )
{
	fn_00718f10( 7, new tMemberCallback<nAsyncClientMissionProcedures::tDisplayCampaignEvent,const nDataStore::tBuffer*>( this, fn_005eba8f ) );
	fn_00719050();
}
