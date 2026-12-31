//	nStoredProcedureArguments__tProcessBattleRequest.cpp
//
//	Name from the exe's RTTI (.?AVtProcessBattleRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tProcessBattleRequest.cpp
// Functions: 0x0054e6d7 to 0x0054e84a, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy (0x00428313)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"
// The classes are in unsorted/nStoredProcedureArguments__tProcessBattleRequest.h; empty lines keep the line numbers.
#include "unsorted/nSwitch__tAddress.h"








#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054e6cb
void fn_0054e6cb() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0054e6d7
nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, tHexPoint param_3, long param_4, long param_5, long param_6, bool param_7 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_2c( param_4 ), field_30( param_5 ), field_34( param_6 ), field_38( param_7 )
{
}

// FUNCTION: STARFLEETOP 0x0054e782
nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054e766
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
