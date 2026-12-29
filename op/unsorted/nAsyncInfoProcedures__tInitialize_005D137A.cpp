// Unit:      unsorted/nAsyncInfoProcedures__tInitialize_005D137A.cpp
// Functions: 0x005d137a to 0x005d1413, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005d1941_owner.h"
#include "unsorted/nAsyncInfoProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/tInfoCtlrS.h"

// The callback for message 0: starts the controller and asks for the campaign's info.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490),
// the name the SDK library gives the address; the cast reaches the body under it.
// FUNCTION: STARFLEETOP 0x005d137a
void nAsyncInfoProcedures::tInitialize::fn_005d137a( const nDataStore::tBuffer* pBuffer )
{
	fn_00719050();

	( (tInfoCtlrS*)field_48 )->fn_005d198b();

	nStoredProcedureArguments::tCampaignInfoRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ) );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x40, &request );
}

// The callback for message 1; the symbol table names it after the response it reads.
// HYPOTHESIS: the class of the member at +0x48 is not recovered; it is cast to the owner of the
// function called on it.
// FUNCTION: STARFLEETOP 0x005d1413
void nAsyncInfoProcedures::tInitialize::fn_005d1413( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tCampaignInfoRequest::tCampaignInfoResponse response;
	input >> response;

	fn_00719050();

	( (fn_005d1941_owner*)field_48 )->fn_005d1941( response.m_10 );
}
