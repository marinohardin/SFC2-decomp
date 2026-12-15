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

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tExistPreparedMissionRequest : public nSwitch::tRequestWithResponse
{
public:
	// HYPOTHESIS: the key's class is not recovered; StreamOut 0x00550923 writes it through the
	// tStreamable operator, then the byte at +0x28 through 0x0042adc1.
	class tPreparedMissionKey : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
		char pad[4];
	};

	// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are not
	// recovered.
	tExistPreparedMissionRequest();
	virtual ~tExistPreparedMissionRequest();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void vfunction3( nDataStore::tInput& input );
	tPreparedMissionKey fKey;
	bool fFlag;
}; }

typedef char nStoredProcedureArguments_tExistPreparedMissionRequest_size_is_0x2c[ sizeof( nStoredProcedureArguments::tExistPreparedMissionRequest ) == 0x2c ? 1 : -1 ];

#endif
