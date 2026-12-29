// Unit:      unsorted/nAsyncDatabaseProcedure__tGetAuctionShips_0056AE26.cpp
// Functions: 0x0056ae26 to 0x0056ae26, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_00556aac_owner.h"
#include "unsorted/fn_005eae6a_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tGetAuctionShips.h"
#include "unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the callback for the request: the database fills the response with the ships on
// auction that the request asks for.
// MATCH-ONLY: the linker folded the getters this calls with others of the same code; the casts
// reach them under the names those addresses have: the request's identifier (+0x18, 0x0055e877),
// float (+0x28, 0x00556aac), vector (+0x2c, 0x005eae6a) and vfunction9 (+0x14, 0x00716950), and
// the response's container (+0x10, 0x0058c2e1).
// FUNCTION: STARFLEETOP 0x0056ae26
void nAsyncDatabaseProcedure::tGetAuctionShips::fn_0056ae26( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetAuctionShipsRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse response;
	fpAsyncDatabase->vfunction10( (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877(),
		( (fn_00556aac_owner&)request ).fn_00556aac(),
		(std::vector<float>*)( (fn_005eae6a_owner&)request ).fn_005eae6a(),
		(std::map<nDatabase::tID, tAuctionItem>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}
