// Unit:      unsorted/nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse.cpp
// Functions: 0x005507a9 to 0x005507f0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tExistPreparedMissionRequest.h"

// HYPOTHESIS: the base is what 0x005507c5 streams first; the byte at +0x10 is taken as a bool.
namespace nStoredProcedureArguments { class tExistPreparedMissionRequest::tExistPreparedMissionResponse : public tDateAndTime
{
public:
	void fn_005507c5( nDataStore::tOutput& output ) const;

protected:
	bool field_10;
}; }

// FUNCTION: STARFLEETOP 0x005507c5
void nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::fn_005507c5( nDataStore::tOutput& output ) const
{
	tDateAndTime::StreamOut( output );
	output << field_10;
}
