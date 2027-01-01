#include <string>
#include "unsorted/nAsyncClientMissionProcedures__tHostNewMissionMsg.h"
#include "Common/MemberCallback.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ebec7
void fn_005ebec7()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005ebf1c
// FUNCTION: STARFLEETOP 0x005ebf10
// FUNCTION: STARFLEETOP 0x005ebedd
std::string g_00c392b8 = "MissionRelayNameC";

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

namespace nAsyncClientMissionProcedures
{

// FUNCTION: STARFLEETOP 0x005ebf29
tHostNewMissionMsg::tHostNewMissionMsg( void* param_1, void* param_2 ) :
	field_44( param_1 ),
	field_48( param_2 )
{
	fn_00718f10( 2, new tMemberCallback<tHostNewMissionMsg,const nDataStore::tBuffer*>( this, fn_005ebfbe ) );
	fn_00719050();
}

}
