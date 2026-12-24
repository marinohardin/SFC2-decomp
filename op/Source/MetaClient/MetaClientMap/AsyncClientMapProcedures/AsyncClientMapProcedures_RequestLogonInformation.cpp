#include "Switch/AsyncProcedure.h"
#include "Switch/Switch.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/fn_0042a480_object.h"

#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tRequestLogonInformation.h"
#include "Common/Thread/ThreadPool.h"
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490), the
// name the SDK library gives the address; the casts below reach the body under it.
#line 11
// The class is in nAsyncClientMapProcedures__tRequestLogonInformation.h beside this unit;
// empty lines keep the line numbers.










using namespace nAsyncClientMapProcedures;
using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x005e13d8
void nAsyncClientMapProcedures::tRequestLogonInformation::vfunction5()
{
	tGetClientCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ), ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(), 0 );

	// The original's validate text gives the line (192) and the getter's name.
#line 192
	validate( tAddressMgr::Instance()->GetCharacterRelayAddress() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 8, &request );
}
