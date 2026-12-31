//	KillPreparedMissionRequest.cpp
//
//	The request that removes a character's prepared missions, and its response's constructor.
//
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tKillPreparedMissionRequest.h"
#include "unsorted/nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse.h"

// FUNCTION: STARFLEETOP 0x00550dbb
nStoredProcedureArguments::tKillPreparedMissionRequest::tKillPreparedMissionResponse::tKillPreparedMissionResponse( int32 param_1 )
	: nSwitch::tResponse( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x00550dd3
nStoredProcedureArguments::tKillPreparedMissionRequest::tKillPreparedMissionRequest()
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x00550e0e ??_GtKillPreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00550e2a ??1tKillPreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00550e5f
void nStoredProcedureArguments::tKillPreparedMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << fFlag;
	output << fKey;
}

// FUNCTION: STARFLEETOP 0x00550e96
void nStoredProcedureArguments::tKillPreparedMissionRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 0;
	if( c != 0 )
	{
#line 104
		validate( 0 );
	}
	else
	{
		fFlag = input.Get() != 0;
		input >> fKey;
	}
}
