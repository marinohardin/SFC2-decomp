// Unit:      unsorted/fn_005B0B1E.cpp
// Functions: 0x005b0b1e to 0x005b0ff0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0054e899_owner.h"
#include "unsorted/nAsyncMapProcedures__tProcessBattle.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"

// The callback for message 23, the request to process a battle: asks the map relay for the
// political tension matrix, or logs a battle that has no location and ends the procedure.
// MATCH-ONLY: the casts reach the request's folded getters (the hex at +0x18, the flag at +0x38)
// and the procedure's address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b0b1e
void nAsyncMapProcedures::tProcessBattle::fn_005b0b1e( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_44;

	tHexPoint location = ( (const fn_0054e899_owner&)field_44 ).fn_0054e899();
	if( location.fn_0055f269() != -1 && location.fn_005e8f21() != -1 )
	{
		fn_00719050();

		nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x18 ) );
		field_1c->fn_00714020( field_1d8.Get(), 0x14, &request );
	}
	else
	{
		nLog::debug << "Battle somehow occurred at location (-1,-1)" << nLog::report;
		if( ( (const nStoredProcedureArguments::tSetPreparedMissionsIDRequest&)field_44 ).fn_00555f85() )
			nLog::debug << "(This mystery battle was pure AI)" << nLog::report;
		vfunction3();
	}
}
