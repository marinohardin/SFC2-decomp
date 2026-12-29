// Unit:      unsorted/nAsyncDatabaseProcedure__tUpdateShips_0056A76E.cpp
// Functions: 0x0056a76e to 0x0056a76e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_00483376_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tUpdateShips.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateShipsRequest.h"
#include "unsorted/tShip.h"
#include "unsorted/tSpecEntry.h"

// The response's implicit destructor uses both; they are defined in other units.
template<> std::vector<nDatabase::tID>::~vector();
template<> std::vector<tShip>::~vector();

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: stores each update, reads the ship back and
// answers with the ships and their identifiers.
// MATCH-ONLY: the linker folded four getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's updates (+0x18, 0x0055e877) and
// its vfunction9 (+0x14, 0x00716950), the response's identifiers (+0x10, 0x0058c2e1) and its
// ships (+0x20, 0x0055d2b3). The ships' push_back (0x00483376) is called as its unit claims it.
// FUNCTION: STARFLEETOP 0x0056a76e
void tUpdateShips::fn_0056a76e( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tUpdateShipsRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	// HYPOTHESIS: the response's constructor is given the request's address; its parameter is
	// declared as a number.
	nStoredProcedureArguments::tUpdateShipsRequest::tUpdateShipsResponse response( (int32)&request );
	for( std::vector<nDatabase::tDatabaseObjectUpdate>::const_iterator it = ( (const std::vector<nDatabase::tDatabaseObjectUpdate>&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).begin();
		it != ( (const std::vector<nDatabase::tDatabaseObjectUpdate>&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).end(); ++it )
	{
		tShip ship;
		fpAsyncDatabase->vfunction43( *it );
		fpAsyncDatabase->vfunction16( it->GetUpdateID(), &ship );
		( (fn_00483376_owner&)( (tSpecEntry&)response ).fn_0055d2b3() ).fn_00483376( (int)&ship );
		( (std::vector<nDatabase::tID>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->push_back( it->GetUpdateID() );
	}

	fn_00719050();
	response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
