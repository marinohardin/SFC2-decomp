//	nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse.h
//
//	Name from the exe's RTTI
//	(.?AVtKillPreparedMissionResponse@tKillPreparedMissionRequest@nStoredProcedureArguments@@),
//	whose base is nSwitch::tResponse. Vftable 0x007b141c: the scalar deleting destructor
//	0x00551971, StreamOut 0x0055f7f5 and StreamIn 0x0055f801. Constructor 0x00550dbb.
//
#if !defined( nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse_h )
#define nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse_h

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tKillPreparedMissionRequest.h"
#include "unsorted/nSwitch__tResponse.h"

// The stream slots only call the base's (StreamIn: tResponse's slot 2, 0x00716280), so the
// response has no member of its own.
namespace nStoredProcedureArguments { class tKillPreparedMissionRequest::tKillPreparedMissionResponse : public nSwitch::tResponse
{
public:
	// 0x00550dbb (ret 4): hands its argument to tResponse's constructor.
	tKillPreparedMissionResponse( int32 param_1 );
	// No destructor is declared: 0x005679ae destroys a local response through tResponse's own.

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
}; }

typedef char nStoredProcedureArguments_tKillPreparedMissionResponse_size_is_0x10[ sizeof( nStoredProcedureArguments::tKillPreparedMissionRequest::tKillPreparedMissionResponse ) == 0x10 ? 1 : -1 ];

#endif
