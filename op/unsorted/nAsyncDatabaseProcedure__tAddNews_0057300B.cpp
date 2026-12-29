// Unit:      unsorted/nAsyncDatabaseProcedure__tAddNews_0057300B.cpp
// Functions: 0x0057300b to 0x0057300b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tAddNews.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tReportNewsRequest.h"
#include "unsorted/tNotifierAgent.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: stores the story, notifies with its ID and sends the
// stored story back.
// MATCH-ONLY: the linker folded the request's getter of its story (+0x18) with
// tGetCharactersRequest's (0x0055e877), and its vfunction9 (+0x14, 0x00716950) with
// tString::mStrLen; the casts reach them under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x0057300b
void tAddNews::fn_0057300b( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tReportNewsRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	tNewsStory story( (const tNewsStory&)( (const nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() );
	fpAsyncDatabase->vfunction37( &story );
	tNotifierAgent agent;
	agent.fn_005cc050( story.GetID() );
	nStoredProcedureArguments::tReportNewsRequest::tReportNewsRequestResponse response( story );
	response.fn_00716310( 0 );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
