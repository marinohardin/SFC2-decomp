// Unit:      unsorted/nAsyncDatabaseProcedure__tLockCurrentTurn_005603A4.cpp
// Functions: 0x005603a4 to 0x005603a4, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBTimeProc/AsyncDatabaseProcedure_LockCurrentTurn.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest__tTurnResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tCampaignInfo.h"

namespace nAsyncDatabaseProcedure
{

// Answers a turn request with the campaign info the database's vfunction25 fills.
// MATCH-ONLY: the linker folded the request's vfunction9 (+0x14, 0x00716950) with
// tString::mStrLen; the cast reaches it under that name.
// FUNCTION: STARFLEETOP 0x005603a4
void tLockCurrentTurn::fn_005603a4( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tTurnRequest request;
	input >> request;

	fn_00719050();
	tCampaignInfo campaignInfo;
	fpAsyncDatabase->vfunction25( &campaignInfo );
	nStoredProcedureArguments::tTurnRequest::tTurnResponse response( campaignInfo );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
