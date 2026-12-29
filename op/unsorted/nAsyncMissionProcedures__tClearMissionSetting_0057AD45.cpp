// Unit:      unsorted/nAsyncMissionProcedures__tClearMissionSetting_0057AD45.cpp
// Functions: 0x0057ad45 to 0x0057ad45, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMissionProcedures__tClearMissionSetting.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tKillPreparedMissionRequest.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00551ced_owner.h"
#include "unsorted/nStoredProcedureArguments__tClearMissionEvent.h"
#include "unsorted/nStoredProcedureArguments__tClearPreparedMissionsIDRequest.h"
#include "unsorted/tAddressMgr.h"

// HYPOTHESIS: the callback for the clear mission event: asks the database to kill the prepared
// missions of the ID the event carries, and to clear that ID.
// The cast names the request's setter by the class it is claimed on.
// FUNCTION: STARFLEETOP 0x0057ad45
void nAsyncMissionProcedures::tClearMissionSetting::fn_0057ad45( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tClearMissionEvent event;
	nDataStore::tInput input( buffer );
	input >> event;

	nStoredProcedureArguments::tKillPreparedMissionRequest killRequest;
	killRequest.fKey = event.field_0c;
	killRequest.fFlag = true;
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x36, &killRequest );

	nStoredProcedureArguments::tClearPreparedMissionsIDRequest clearRequest;
	( (fn_00551ced_owner&)clearRequest ).fn_00551ced( (const fn_00551ced_arg&)event.field_0c );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x25, &clearRequest );

	fn_00719050();
}
