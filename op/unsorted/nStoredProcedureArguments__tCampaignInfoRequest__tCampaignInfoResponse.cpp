// Unit:      unsorted/nStoredProcedureArguments__tCampaignInfoRequest__tCampaignInfoResponse.cpp
// Functions: 0x00573cc3 to 0x00573e1c, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tGetCampaignInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the database's answer: reads the campaign infos locked for
// update and sends the first one back in the response. A member of the procedure, not the
// response's constructor: it takes the buffer and uses the procedure's switch and database.
// MATCH-ONLY: the original calls request.vfunction9(), which returns the member at +0x14; the
// linker folded that body with tString::mStrLen (0x00716950), and the cast names it by its one
// symbol.
// FUNCTION: STARFLEETOP 0x00573cc3
void tGetCampaignInfo::fn_00573cc3( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tCampaignInfoRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();

	std::vector<tCampaignInfo> campaignInfos;
	fpAsyncDatabase->vfunction20( &campaignInfos, 1 );

	nStoredProcedureArguments::tCampaignInfoRequest::tCampaignInfoResponse response;
	if( campaignInfos.size() == 0 )
	{
		response.fn_00716310( 2 );
	}
	else
	{
		response.fn_00716310( 0 );
	}
	response.m_10 = campaignInfos[0];
	field_1c->fn_00714020( request.vfunction8().Get(), reinterpret_cast<tString*>( &request )->mStrLen(), &response );
}

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00573e1c ??1tCampaignInfoResponse@tCampaignInfoRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00573e51 ??_GtCampaignInfoResponse@tCampaignInfoRequest@nStoredProcedureArguments@@UAEPAXI@Z

}
