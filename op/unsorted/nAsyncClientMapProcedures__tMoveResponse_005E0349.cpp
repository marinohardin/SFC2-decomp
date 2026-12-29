// Unit:      unsorted/nAsyncClientMapProcedures__tMoveResponse_005E0349.cpp
// Functions: 0x005e0349 to 0x005e0349, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tMoveResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"
#include "unsorted/tMetaClientMapPanel.h"

// Hands the map server's answer to a move to the map panel.
// The relay is the map panel (0x005e55be passes itself to the constructor).
// FUNCTION: STARFLEETOP 0x005e0349
void nAsyncClientMapProcedures::tMoveResponse::fn_005e0349( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kMoveResponse" << nLog::report;

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse response;
	input >> response;

	fn_00719050();

	( (tMetaClientMapPanel*)field_44 )->fn_005e81db( response );
}
