// Unit:      unsorted/nAsyncShipProcedures__tGetShips_0058793A.cpp
// Functions: 0x0058793a to 0x00587a13, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tGetShips.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"
#include "Common/Thread/ThreadPool.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/fn_0053e0e7_assign.h"

// HYPOTHESIS: the callback for the request: asks the database for the ships the request names.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x0055e877,
// 0x00719490).
// FUNCTION: STARFLEETOP 0x0058793a
void nAsyncShipProcedures::tGetShips::fn_0058793a( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_44;

	fn_00719050();

	nStoredProcedureArguments::tGetShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ) );
	(std::vector< nDatabase::tID >&)( (const nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() = ( (const nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877();
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 5, &request );
}

// FUNCTION: STARFLEETOP 0x00587a13
void nAsyncShipProcedures::tGetShips::fn_00587a13( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();
	nSwitch::tRequestWithResponse* request = &field_44;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}
