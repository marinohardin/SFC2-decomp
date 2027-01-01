// Unit:      unsorted/fn_005CE66D.cpp
// Functions: 0x005ce66d to 0x005ce79e, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ce657
void fn_005ce657()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string at 0x00c388b8; its name is not known.
// FUNCTION: STARFLEETOP 0x005ce6ac
// FUNCTION: STARFLEETOP 0x005ce6a0
// FUNCTION: STARFLEETOP 0x005ce66d
std::string g_00c388b8 = "MessengerRelayNameC";

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMessengerProcedures__tRelayMessage.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005ce6b9
nAsyncMessengerProcedures::tRelayMessage::tRelayMessage() :
	field_7c( 0 )
{
	fn_00718f10( 2, new tMemberCallback<tRelayMessage,const nDataStore::tBuffer*>( this, fn_005ce7f5 ) );
	fn_00718f10( 3, new tMemberCallback<tRelayMessage,const nDataStore::tBuffer*>( this, fn_005ce91d ) );
	fn_00718f10( 4, new tMemberCallback<tRelayMessage,const nDataStore::tBuffer*>( this, fn_005ceaf3 ) );
	fn_00718f10( 5, new tMemberCallback<tRelayMessage,const nDataStore::tBuffer*>( this, fn_005cec58 ) );
	fn_00719050();
}
