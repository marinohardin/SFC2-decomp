#include <string>
#include "Common/MemberCallback.h"
#include "Tiger/tvectormath.h"
#include "unsorted/nAsyncClientMessengerProcedures__tAcceptMessage.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00601243
void fn_00601243()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string constructed from a literal; its dynamic initializer is this function.
// FUNCTION: STARFLEETOP 0x00601298
// FUNCTION: STARFLEETOP 0x0060128c
// FUNCTION: STARFLEETOP 0x00601259
std::string g_00c39fe0 = "MessengerRelayNameC";

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x006012aa
tMatrix g_00c39f98;

// FUNCTION: STARFLEETOP 0x006012bc
nAsyncClientMessengerProcedures::tAcceptMessage::tAcceptMessage()
{
	fn_00718f10( 2, new tMemberCallback<tAcceptMessage,const nDataStore::tBuffer*>( this, fn_00601343 ) );
	fn_00719050();
}
