#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DateAndTime.h"

// Unit:      unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest__tGetPoliticalTensionMatrixResponse_0055CDCD.cpp
// Functions: 0x0055cdcd to 0x0055cdf5, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055cdcd
void tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut, the body the linker shares with
	// nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	output << m_10;
}

// FUNCTION: STARFLEETOP 0x0055cdf5
void tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	input >> m_10;
}

};
