// Unit:      unsorted/nAsyncChatPanelProcedures__tInitialize_005F6EF7.cpp
// Functions: 0x005f6ef7 to 0x005f6ef7, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncChatPanelProcedures__tInitialize.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse.h"
#include "unsorted/tObject_005d27f1.h"

// The callback for the message 0: asks the chat relay for the chat server's description.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490),
// the name the SDK library gives the address; the cast reaches the body under it.
// HYPOTHESIS: the object fn_005d27f1 returns is laid out as fn_005d2a41_Object.
// FUNCTION: STARFLEETOP 0x005f6ef7
void nAsyncChatPanelProcedures::tInitialize::fn_005f6ef7( const nDataStore::tBuffer* pBuffer )
{
	nLog::info << "MetaClient: kInitialize (Chat)" << nLog::report;
	fn_00719050();

	nStoredProcedureArguments::tRequestChatServerInfo request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ) );
	field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d3264().Get(), 4, &request );
}
