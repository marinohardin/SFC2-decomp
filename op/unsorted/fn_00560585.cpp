// Unit:      unsorted/fn_00560585.cpp
// Functions: 0x00560585 to 0x0056058a, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBTimeProc/AsyncDatabaseProcedure_UnlockCurrentTurn.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest__tTurnResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tCampaignInfo.h"

namespace nAsyncDatabaseProcedure
{

// Hands the request's campaign info to the database's vfunction48, which updates the stored
// one, and answers with it.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's campaign info (+0x18,
// 0x0055e877) and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x0056058a
void tUnlockCurrentTurn::fn_0056058a( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tTurnRequest request;
	input >> request;

	fn_00719050();
	fpAsyncDatabase->vfunction48( (tCampaignInfo*)&( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() );
	nStoredProcedureArguments::tTurnRequest::tTurnResponse response( (const tCampaignInfo&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
