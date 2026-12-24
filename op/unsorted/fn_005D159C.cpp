// Unit:      unsorted/fn_005D159C.cpp
// Functions: 0x005d159c to 0x005d162d, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_005d1c99_owner.h"
#include "unsorted/nAsyncInfoProcedures__tRequestInfo.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"

// The callback for message 3.
// HYPOTHESIS: the class of the member at +0x44 is not recovered; it is cast to the owner of the
// function called on it, whose parameter, the campaign's address, is declared as an int there.
// FUNCTION: STARFLEETOP 0x005d162d
void nAsyncInfoProcedures::tRequestInfo::fn_005d162d( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tCampaignInfoRequest::tCampaignInfoResponse response;
	input >> response;

	fn_00719050();

	( (fn_005d1c99_owner*)field_44 )->fn_005d1c99( (int)&response.m_10 );
}
