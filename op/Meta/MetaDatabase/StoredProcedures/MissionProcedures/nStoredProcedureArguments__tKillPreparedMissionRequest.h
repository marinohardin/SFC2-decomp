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

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tPreparedMissionKey.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "Common/Database/DatabaseID.h"

namespace nStoredProcedureArguments { class tKillPreparedMissionRequest : public nSwitch::tRequestWithResponse
{
public:
	// StreamOut 0x00550e5f writes the byte at +0x18 through 0x0042adc1, then the key through
	// the tStreamable operator.

	// RTTI .?AVtKillPreparedMissionResponse@tKillPreparedMissionRequest@nStoredProcedureArguments@@;
	// declared in unsorted/nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse.h.
	class tKillPreparedMissionResponse;

	tKillPreparedMissionRequest();
	// No destructor is declared: 0x00550e2a and 0x005679ae (a local request, destroyed in place)
	// store no vftable, so it is the implicit one.
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	// Declared so that the class is not abstract; its body still has the name vfunction3.
	virtual void StreamIn( nDataStore::tInput& input );
	virtual void vfunction3( nDataStore::tInput& input );
	bool fFlag;
	// The constructor (0x00550dd3) builds a tID here.
	nDatabase::tID fKey;
}; }

typedef char nStoredProcedureArguments_tKillPreparedMissionRequest_size_is_0x2c[ sizeof( nStoredProcedureArguments::tKillPreparedMissionRequest ) == 0x2c ? 1 : -1 ];

#endif
