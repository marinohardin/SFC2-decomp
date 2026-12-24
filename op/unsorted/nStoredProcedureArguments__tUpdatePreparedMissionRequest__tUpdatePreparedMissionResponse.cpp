// Unit:      unsorted/nStoredProcedureArguments__tUpdatePreparedMissionRequest__tUpdatePreparedMissionResponse.cpp
// Functions: 0x00551959 to 0x00551959, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tUpdatePreparedMissionRequest.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments { class tUpdatePreparedMissionRequest::tUpdatePreparedMissionResponse : public nSwitch::tResponse
{
public:
	tUpdatePreparedMissionResponse( int32 result );
}; }

// FUNCTION: STARFLEETOP 0x00551959
nStoredProcedureArguments::tUpdatePreparedMissionRequest::tUpdatePreparedMissionResponse::tUpdatePreparedMissionResponse( int32 result )
	: nSwitch::tResponse( result )
{
}
