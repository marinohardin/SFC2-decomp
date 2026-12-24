// Unit:      unsorted/fn_0057C000.cpp
// Functions: 0x0057c354 to 0x0057c4ec, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/AddPreparedMissionRequest.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0053f22f_owner.h"
#include "unsorted/nStoredProcedureArguments__tMissionMatchEvent.h"
#include "unsorted/tAddressMgr.h"

using nException::tBaseException;

// HYPOTHESIS: the callback for the match event: keeps the event's value, gives the prepared
// missions the character's ID and asks the database to add them.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: tID::GetObjectID is tBaseException::GetFile
// (0x006fd600), tAsyncProcedure::fn_00719490 is tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x0057c354
void nAsyncMissionProcedures::tMatchCharacter::fn_0057c354( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMissionMatchEvent event;
	nDataStore::tInput input( buffer );
	input >> event;

	nDatabase::tID characterID = event.field_0c;
	field_308 = event.field_1c;
	( (fn_0053f22f_owner&)field_320 ).fn_0053f281( characterID );
	nLog::info << "MM (" << (int32u)( (tBaseException&)characterID ).tBaseException::GetFile() << "): Received MissionMatch" << nLog::report;

	fn_00719050();
	nStoredProcedureArguments::tAddPreparedMissionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), field_320, true );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x33, &request );
}
