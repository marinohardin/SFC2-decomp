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

// HYPOTHESIS: the base is what 0x005507c5 streams first; the byte at +0x10 is taken as a bool.
namespace nStoredProcedureArguments { class tExistPreparedMissionRequest::tExistPreparedMissionResponse : public tDateAndTime
{
public:
	void fn_005507c5( nDataStore::tOutput& output ) const;
	void fn_005507f0( nDataStore::tInput& input );

protected:
	bool field_10;
}; }

// FUNCTION: STARFLEETOP 0x005507c5
void nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::fn_005507c5( nDataStore::tOutput& output ) const
{
	tDateAndTime::StreamOut( output );
	output << field_10;
}

// HYPOTHESIS: the call to nSwitch::tResponse::StreamIn suggests tResponse is the real base; the
// declaration above keeps tDateAndTime, whose StreamOut the linker shares with tResponse's.
// MATCH-ONLY: the cast names that call.
// FUNCTION: STARFLEETOP 0x005507f0
void nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::fn_005507f0( nDataStore::tInput& input )
{
	((nSwitch::tResponse*)this)->tResponse::StreamIn( input );
	field_10 = input.Get() != 0;
}
