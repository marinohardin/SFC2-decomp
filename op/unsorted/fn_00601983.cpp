#include "Switch/AsyncProcedure.h"
#include "Common/Log/LogStream.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"

#include "unsorted/tMetaClientPlayerListPanel.h"







#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff.h"
// The class is in unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff.h; empty lines
// keep the line numbers.













using namespace nAsyncClientPlayerListProcedures;
using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00601983
void nAsyncClientPlayerListProcedures::tCharacterLoggedOff::fn_00601983( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kCharacterLoggedOff" << nLog::report;

	nDataStore::tInput input( buffer );
	tNotifyEvent event;
	input >> event;

	fn_00719050();

	field_44->fn_00603bfb( event.fn_005e8f25() );
}
