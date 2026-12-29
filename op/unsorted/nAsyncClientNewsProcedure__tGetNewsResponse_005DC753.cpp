// Unit:      unsorted/nAsyncClientNewsProcedure__tGetNewsResponse_005DC753.cpp
// Functions: 0x005dc753 to 0x005dc753, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/MetaClient/MetaClientNews/AsyncClientNewsProcedures/nAsyncClientNewsProcedure__tGetNewsResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"
#include "unsorted/tMetaClientNewsCtlrC.h"

// Hands every story of the news server's response to the news controller.
// FUNCTION: STARFLEETOP 0x005dc753
void nAsyncClientNewsProcedure::tGetNewsResponse::fn_005dc753( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kGetNewsResponse" << nLog::report;

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetNewsRequest::tGetNewsResponse response;
	input >> response;

	fn_00719050();

	for( std::list< tNewsStory >::iterator story = response.field_10.begin(); story != response.field_10.end(); ++story )
	{
		fCtlr->fn_005dd3e8( *story );
	}
}
