//	nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse.h: names and base from the exe's RTTI, vftable 0x007b139c.

#ifndef nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse_h
#define nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse_h 1

#include "unsorted/nSwitch__tResponse.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tExistPreparedMissionRequest.h"

// No destructor is declared: the table's slot 0 (0x00551971) is a deleting destructor the linker
// shares with other responses, so nothing shows a destructor of this class.
namespace nStoredProcedureArguments { class tExistPreparedMissionRequest::tExistPreparedMissionResponse : public nSwitch::tResponse
{
public:
	// 0x005507a9: hands its argument to tResponse's constructor and clears +0x10.
	tExistPreparedMissionResponse( int32 param_1 );
	// HYPOTHESIS: slots 1 and 2, which are tStreamable's StreamOut and StreamIn; they keep the
	// names their claims have.
	void fn_005507c5( nDataStore::tOutput& output ) const;
	void fn_005507f0( nDataStore::tInput& input );

	// HYPOTHESIS: the byte at +0x10, taken as a bool; public because 0x0057d899 reads it inline.
	bool field_10;
}; }

#endif	// nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse_h
