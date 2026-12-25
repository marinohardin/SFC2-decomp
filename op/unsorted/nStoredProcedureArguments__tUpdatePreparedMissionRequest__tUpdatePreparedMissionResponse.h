//	nStoredProcedureArguments__tUpdatePreparedMissionRequest__tUpdatePreparedMissionResponse.h
//
//	The response of tUpdatePreparedMissionRequest (constructor 0x00551959).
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
