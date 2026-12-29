// Unit:      unsorted/nAsyncInfoProcedures__tRequestInfo_005D159C.cpp
// Functions: 0x005d159c to 0x005d162d, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005d1c99_owner.h"
#include "unsorted/nAsyncInfoProcedures__tRequestInfo.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// The callback for message 2: asks for the campaign, to be answered with message 3.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490),
// the name the SDK library gives the address; the cast reaches the body under it.
// HYPOTHESIS: the object fn_005d27f1 returns is tAddressMgr, whose method is called on it.
// FUNCTION: STARFLEETOP 0x005d159c
void nAsyncInfoProcedures::tRequestInfo::fn_005d159c( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tCampaignInfoRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ) );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->fn_005d2d7e().Get(), 0x40, &request );
}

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
