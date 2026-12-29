// Unit:      unsorted/nAsyncClientShipProcedures__tCharacterChanged_005F1A86.cpp
// Functions: 0x005f1a86 to 0x005f1a86, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nAsyncClientShipProcedures__tCharacterChanged.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "unsorted/tMetaClientShipPanelCreator.h"	// tMetaClientShipPanel

// The callback for a change of the character: reads the event, whose content it does not use, and
// tells the ship panel.
// FUNCTION: STARFLEETOP 0x005f1a86
void nAsyncClientShipProcedures::tCharacterChanged::fn_005f1a86( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kCharacterChanged (Ship)" << nLog::report;

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tNotifyEvent event;
	input >> event;

	fn_00719050();

	( (tMetaClientShipPanel*)field_44 )->fn_005f395e();
}
