//	nStoredProcedureArguments__tUpdatePreparedMissionRequest__tUpdatePreparedMissionResponse.h
//
//	The answer to the request that writes a character's prepared missions back. Constructor
//	0x00551959, in the unit of the same name.
//
#if !defined( nStoredProcedureArguments__tUpdatePreparedMissionRequest__tUpdatePreparedMissionResponse_h )
#define nStoredProcedureArguments__tUpdatePreparedMissionRequest__tUpdatePreparedMissionResponse_h

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tUpdatePreparedMissionRequest.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments { class tUpdatePreparedMissionRequest::tUpdatePreparedMissionResponse : public nSwitch::tResponse
{
public:
	tUpdatePreparedMissionResponse( int32 result );
}; }

#endif
