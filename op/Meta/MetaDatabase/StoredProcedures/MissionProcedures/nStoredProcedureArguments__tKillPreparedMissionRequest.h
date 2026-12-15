//	nStoredProcedureArguments__tKillPreparedMissionRequest.h
//
//	Name and namespace from the exe's RTTI
//	(.?AVtKillPreparedMissionRequest@nStoredProcedureArguments@@), whose base is
//	nSwitch::tRequestWithResponse. Vftable 0x007b142c: the scalar deleting destructor
//	0x00550e0e, StreamOut 0x00550e5f, StreamIn 0x00550e96, then the base's slots.
//	Constructor 0x00550dd3, destructor 0x00550e2a.
//
#if !defined( nStoredProcedureArguments__tKillPreparedMissionRequest_h )
#define nStoredProcedureArguments__tKillPreparedMissionRequest_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tKillPreparedMissionRequest : public nSwitch::tRequestWithResponse
{
public:
	// HYPOTHESIS: the key's class is not recovered; StreamOut 0x00550e5f writes the byte at
	// +0x18 through 0x0042adc1, then the key through the tStreamable operator.
	class tPreparedMissionKey : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
		char pad[4];
	};

	// RTTI .?AVtKillPreparedMissionResponse@tKillPreparedMissionRequest@nStoredProcedureArguments@@;
	// declared in unsorted/nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse.h.
	class tKillPreparedMissionResponse;

	tKillPreparedMissionRequest();
	virtual ~tKillPreparedMissionRequest();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void vfunction3( nDataStore::tInput& input );
	bool fFlag;
	tPreparedMissionKey fKey;
}; }

typedef char nStoredProcedureArguments_tKillPreparedMissionRequest_size_is_0x2c[ sizeof( nStoredProcedureArguments::tKillPreparedMissionRequest ) == 0x2c ? 1 : -1 ];

#endif
