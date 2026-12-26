// Unit:      unsorted/nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse.cpp
// Functions: 0x005507a9 to 0x005507f0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: keeps tInput::Get out of line, as the original calls it (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET

#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tExistPreparedMissionRequest.h"

// The class is in unsorted/nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse.h; empty lines keep the line numbers.
#include "unsorted/nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse.h"

// FUNCTION: STARFLEETOP 0x005507a9
nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::tExistPreparedMissionResponse( int32 param_1 )
	: tResponse( param_1 ), field_10( false )
{
}
// MATCH-ONLY: the cast names the base's StreamOut, whose body the linker shares with
// tDateAndTime's, by the name the symbol table has for it.
// FUNCTION: STARFLEETOP 0x005507c5
void nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::fn_005507c5( nDataStore::tOutput& output ) const
{
	((const tDateAndTime*)this)->tDateAndTime::StreamOut( output );
	output << field_10;
}



// FUNCTION: STARFLEETOP 0x005507f0
void nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::fn_005507f0( nDataStore::tInput& input )
{
	this->tResponse::StreamIn( input );
	field_10 = input.Get() != 0;
}
