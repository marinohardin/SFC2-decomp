// Unit:      unsorted/nAsyncShipProcedures__tScrapShips_00588E23.cpp
// Functions: 0x00588e23 to 0x00588e23, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tScrapShips.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"

// HYPOTHESIS: the callback for the request: asks the database to scrap the ships.
// MATCH-ONLY: the cast reaches the folded getter 0x00719490 under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x00588e23
void nAsyncShipProcedures::tScrapShips::fn_00588e23( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	nStoredProcedureArguments::tScrapShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 10 ) );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x3a, &request );
}
