// Unit:      unsorted/nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse.cpp
// Functions: 0x0055f7f5 to 0x0055f801, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse.h"
#include "Common/DateAndTime.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055f7e9
void fn_0055f7e9() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0055f7f5
void nStoredProcedureArguments::tKillPreparedMissionRequest::tKillPreparedMissionResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
}

// FUNCTION: STARFLEETOP 0x0055f801
void nStoredProcedureArguments::tKillPreparedMissionRequest::tKillPreparedMissionResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
}
