// Unit:      unsorted/nAsyncDatabaseProcedure__tScrapShips_0056BE82.cpp
// Functions: 0x0056be82 to 0x0056be82, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tScrapShips.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest__tScrapShipsResponse.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: has the database scrap the ships the request's two
// numbers select, which fills the response's identifiers, and sends the response.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's second number (+0x1c,
// 0x0055e613), the response's identifiers (+0x10, 0x0058c2e1) and the request's vfunction9
// (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x0056be82
void tScrapShips::fn_0056be82( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tScrapShipsRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsResponse response( (int32)&request );
	fpAsyncDatabase->vfunction53( request.fn_0055e877(),
		(const long&)( (nStoredProcedureArguments::tSellShipRequest&)request ).fn_0055e613(),
		(std::vector<nDatabase::tID>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
