#include <string>
#include "unsorted/nAsyncClientMissionProcedures__tDisplayCampaignEvent.h"
#include "Common/MemberCallback.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005eb945
void fn_005eb945()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005eb99a
// FUNCTION: STARFLEETOP 0x005eb98e
// FUNCTION: STARFLEETOP 0x005eb95b
std::string g_00c392a8 = "MissionRelayNameC";

// HYPOTHESIS: a tMatrix global at 0x00c39260; its name is not known.
// FUNCTION: STARFLEETOP 0x005eb9ac
tMatrix g_00c39260;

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
