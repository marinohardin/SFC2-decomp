// Unit:      unsorted/nAsyncDatabaseProcedure__tGetShips_00567D47.cpp
// Functions: 0x00567d47 to 0x00567d47, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tGetShips.h"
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

// HYPOTHESIS: the callback for the request: reads the ships asked for into the response and sends
// it. The status is 1 when the count differs from the number asked for.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifiers (+0x18, 0x0055e877),
// the response's ships (+0x10, 0x0058c2e1) and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00567d47
void tGetShips::fn_00567d47( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetShipsRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse response( &request );
	fpAsyncDatabase->vfunction9( ( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877(),
		(std::vector<tShip>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1(), 1 );
	if( !( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877().empty()
		&& ( (std::vector<tShip>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->size()
			!= ( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877().size() )
		response.fn_00716310( 1 );
	else
		response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
