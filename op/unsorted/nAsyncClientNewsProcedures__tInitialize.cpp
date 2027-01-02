#include "unsorted/nAsyncClientNewsProcedures__tInitialize.h"
// The classes are in nAsyncClientNewsProcedures__tInitialize.h; empty lines keep the line numbers.
#include "Common/Log/LogStream.h"
#include "unsorted/tNotifierAgent.h"



































using namespace nAsyncClientNewsProcedures;

// FUNCTION: STARFLEETOP 0x005dca97
// FUNCTION: STARFLEETOP 0x005dcab3
tInitialize::~tInitialize()
{
}

// The callback for the message 0.
// FUNCTION: STARFLEETOP 0x005dcabe
void nAsyncClientNewsProcedures::tInitialize::fn_005dcabe( const nDataStore::tBuffer* pBuffer )
{
	nLog::info << "MetaClient: kInitialize (News)" << nLog::report;
	fn_00719050();

	tNotifierAgent agent;
	agent.fn_005cc742( fpMyRelay->vfunction8(), 3 );
}

// FUNCTION: STARFLEETOP 0x005dcb27
void tInitialize::vfunction5()
{
	fpMyRelay->vfunction7();
	field_48->fn_005dd5a9();
}
