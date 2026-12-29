// Unit:      unsorted/nAsyncDatabaseProcedure__tGetShipsForUpdate_00567F57.cpp
// Functions: 0x00567f57 to 0x00567f57, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tGetShipsForUpdate.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tShip.h"

// Written out in unsorted/fn_00483000.cpp (0x0048333e).
template<> std::vector<tShip>::~vector();

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the ships asked for into the response, with 0
// for the database's last argument where tGetShips passes 1, and sends it with the status 0.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifiers (+0x18, 0x0055e877),
// the response's ships (+0x10, 0x0058c2e1) and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00567f57
void tGetShipsForUpdate::fn_00567f57( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetShipsRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse response( &request );
	response.fn_00716310( 0 );
	fpAsyncDatabase->vfunction9( ( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877(),
		(std::vector<tShip>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1(), 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
