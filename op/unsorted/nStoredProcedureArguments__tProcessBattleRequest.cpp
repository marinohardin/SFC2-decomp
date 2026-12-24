//	nStoredProcedureArguments__tProcessBattleRequest.cpp
//
//	Name from the exe's RTTI (.?AVtProcessBattleRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tProcessBattleRequest.cpp
// Functions: 0x0054e6d7 to 0x0054e84a, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_GET
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"
// The classes are in unsorted/nStoredProcedureArguments__tProcessBattleRequest.h; empty lines keep the line numbers.















// FUNCTION: STARFLEETOP 0x0054e782
nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054e7b9
nStoredProcedureArguments::tProcessBattleRequest::~tProcessBattleRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054e7f4
void nStoredProcedureArguments::tProcessBattleRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18 << (int32u)field_2c << (int32u)field_30 << (int32u)field_34 << field_38;
}

// FUNCTION: STARFLEETOP 0x0054e84a
void nStoredProcedureArguments::tProcessBattleRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> *(int32u*)&field_2c >> *(int32u*)&field_30 >> *(int32u*)&field_34 >> field_38;
}
