// Unit:      unsorted/nAsyncClientPlayerListProcedures__tCharacterReceived_00601E24.cpp
// Functions: 0x00601e24 to 0x00601e24, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterReceived.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_00553d1a_owner.h"
#include "unsorted/fn_00603d8f_object.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"

// The callback for message 4: hands the received character to the panel.
// MATCH-ONLY: the casts reach 0x00553d1a and 0x00603d8f under the placeholder classes they are
// claimed with; the first is the response, the second the panel the constructor was given.
// FUNCTION: STARFLEETOP 0x00601e24
void nAsyncClientPlayerListProcedures::tCharacterReceived::fn_00601e24( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kCharacterReceived" << nLog::report;

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse response;
	input >> response;

	fn_00719050();

	if( ( (fn_00553d1a_owner&)response ).fn_00553d1a() )
	{
		( (fn_00603d8f_object*)field_44 )->fn_00603d8f( (int)( (fn_00553d1a_owner&)response ).fn_00553d1a() );
	}
}
