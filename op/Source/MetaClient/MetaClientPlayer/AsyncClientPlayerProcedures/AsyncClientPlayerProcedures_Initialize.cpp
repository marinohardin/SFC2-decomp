#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientPlayerProcedures__tInitialize.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientPlayerProcedures;

// Empty lines keep the validate on the original's line, 37.
#include <stdlib.h>
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x005fdde2
void fn_005fdde2()
{
	atexit( fn_004bd431 );
}









// FUNCTION: STARFLEETOP 0x005fddee
nAsyncClientPlayerProcedures::tInitialize::tInitialize( fn_005fe093_class* relay ) :
	fpMyRelay( relay )
{
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005fded2 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005fdfe8 ) );
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x005fdeab
// FUNCTION: STARFLEETOP 0x005fdec7
tInitialize::~tInitialize()
{
}

#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"

// The validate below is on the original's line, 68.
// The callback for message 0: registers the panel with the clock for the turn breaks.
// MATCH-ONLY: the cast to tThreadPool reaches the folded getter 0x00719490 under the name the
// symbol table has.
// FUNCTION: STARFLEETOP 0x005fded2
void nAsyncClientPlayerProcedures::tInitialize::fn_005fded2( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kInitialize (Player)" << nLog::report;

	fn_00719050();

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), fpMyRelay->vfunction8(), 1 );

	validate( tAddressMgr::Instance()->GetClockRelayAddress() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress(), 2, &request );
}
