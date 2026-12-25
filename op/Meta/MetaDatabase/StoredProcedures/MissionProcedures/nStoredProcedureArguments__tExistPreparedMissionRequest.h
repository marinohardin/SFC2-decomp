//	nStoredProcedureArguments__tExistPreparedMissionRequest.h
//
//	Name and namespace from the exe's RTTI
//	(.?AVtExistPreparedMissionRequest@nStoredProcedureArguments@@), whose base is
//	nSwitch::tRequestWithResponse. Vftable 0x007b13ac: the scalar deleting destructor
//	0x0055084c, StreamOut 0x00550923, StreamIn 0x0055095b, then the base's slots.
//	Constructors 0x00550811 and 0x0055089d, destructor 0x00550868.
//
#if !defined( nStoredProcedureArguments__tExistPreparedMissionRequest_h )
#define nStoredProcedureArguments__tExistPreparedMissionRequest_h

#include "Common/Database/DatabaseID.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tPreparedMissionKey.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tExistPreparedMissionRequest : public nSwitch::tRequestWithResponse
{
public:
	// StreamOut 0x00550923 writes the key through the tStreamable operator, then the byte at
	// +0x28 through 0x0042adc1.

	// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are not
	// recovered.
	tExistPreparedMissionRequest();
	// 0x0055089d takes the key as a tID by value (destroyed through ~tID at the end, ret 0x1c)
	// and copies it into +0x18 inline, then stores the last argument's byte at +0x28.
	tExistPreparedMissionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID id, bool flag );
	// No destructor is declared: 0x00550868 stores no vftable, so it is the implicit one.
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	// Declared so that the class is not abstract; its body still has the name vfunction3.
	virtual void StreamIn( nDataStore::tInput& input );
	virtual void vfunction3( nDataStore::tInput& input );
	// The constructor 0x0055089d copy-constructs this member from a tID argument.
	nDatabase::tID fKey;
	bool fFlag;

	class tExistPreparedMissionResponse;
}; }

typedef char nStoredProcedureArguments_tExistPreparedMissionRequest_size_is_0x2c[ sizeof( nStoredProcedureArguments::tExistPreparedMissionRequest ) == 0x2c ? 1 : -1 ];

#endif
