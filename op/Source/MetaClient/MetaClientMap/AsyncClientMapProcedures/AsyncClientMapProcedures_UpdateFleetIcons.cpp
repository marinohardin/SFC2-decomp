#include "Switch/AsyncProcedure.h"
#include "Switch/Switch.h"
#include "Common/Log/LogStream.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest.h"
#include "unsorted/fn_0042a480_object.h"

#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tUpdateFleetIcons.h"
#include "Common/Thread/ThreadPool.h"
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490), the
// name the SDK library gives the address; the casts below reach the body under it.
#line 12
// The class is in nAsyncClientMapProcedures__tUpdateFleetIcons.h beside this unit; empty lines
// keep the line numbers.











using namespace nAsyncClientMapProcedures;
using namespace nStoredProcedureArguments;











































// FUNCTION: STARFLEETOP 0x005e189d
void nAsyncClientMapProcedures::tUpdateFleetIcons::fn_005e189d( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kUpdateFleetIcons" << nLog::report;

	fn_00719050();




	tGetFleetDataRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );

	validate( tAddressMgr::Instance()->GetCharacterRelayAddress() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 15, &request );
}
