// Unit:      unsorted/nAsyncTimeProcedures__tInitialize_005C5A63.cpp
// Functions: 0x005c5a63 to 0x005c5aec, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncTimeProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest__tTurnResponse.h"
#include "unsorted/fn_005c5e5a_owner.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has

// HYPOTHESIS: the callback that starts the procedure: asks for the campaign's info. The buffer is
// not read.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490),
// the name the cast gives it.
// FUNCTION: STARFLEETOP 0x005c5a63
void nAsyncTimeProcedures::tInitialize::fn_005c5a63( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tTurnRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ) );
	field_1c->fn_00714020( field_48.Get(), 2, &request );
}

// HYPOTHESIS: the callback for the answer: gives the relay the campaign's clock position and starts
// its clock.
// MATCH-ONLY: the cast names the response's getter, which returns its campaign info, by the one
// symbol 0x0058c2e1 has.
// FUNCTION: STARFLEETOP 0x005c5aec
void nAsyncTimeProcedures::tInitialize::fn_005c5aec( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tTurnRequest::tTurnResponse response;
	input >> response;

	fn_00719050();

	( (fn_005c5e5a_target*)field_44 )->fn_005c6e71( ( (tCampaignInfo&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).m_108 );
	( (fn_005c5e5a_target*)field_44 )->fn_005c6b26();
}
