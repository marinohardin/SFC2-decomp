// Unit:      unsorted/nAsyncNewsProcedures__tAcceptNews_005A53BD.cpp
// Functions: 0x005a53bd to 0x005a549b, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncNewsProcedures__tAcceptNews.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tAddressMgr.h"

// The callback for the reported story: passes it on in a request of its own.
// MATCH-ONLY: the linker folded the getters this calls with others of the same code; the casts
// reach them under the names the symbol table has. The request's story (its +0x18, 0x0055e877) is
// read by tGetCharactersRequest's getter.
// FUNCTION: STARFLEETOP 0x005a53bd
void nAsyncNewsProcedures::tAcceptNews::fn_005a53bd( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;
	fn_00719050();

	nStoredProcedureArguments::tReportNewsRequest request( (const tNewsStory&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877(), (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ) );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x3d, &request );
}

// The callback for the answer: hands it to the sender of the story, if that one asked for a
// reply. The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x005a549b
void nAsyncNewsProcedures::tAcceptNews::fn_005a549b( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tReportNewsRequest::tReportNewsRequestResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	if( request.vfunction7() )
		nSwitch::tSwitch::fn_00713b20()->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
