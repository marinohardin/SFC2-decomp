// Unit:      Meta/Servers/Time/AsyncTimeProcedures/AsyncTimeProcedures_RegisterForTurnBreak.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nAsyncTimeProcedures__tRegisterForTurnBreak.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c5ba8
void fn_005c5ba8()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005c5bb4
nAsyncTimeProcedures::tRegisterForTurnBreak::tRegisterForTurnBreak( void* relay ) :
	fRelay( relay )
{
#line 34
	validate( relay );
#line 21
	fn_00718f10( 2, new tMemberCallback<tRegisterForTurnBreak, const nDataStore::tBuffer*>( this, fn_005c5c6f ) );
	fn_00719050();
}
