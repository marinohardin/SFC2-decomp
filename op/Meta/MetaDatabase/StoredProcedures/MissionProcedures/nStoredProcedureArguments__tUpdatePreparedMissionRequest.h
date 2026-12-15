//	nStoredProcedureArguments__tUpdatePreparedMissionRequest.h
//
//	Name and namespace from the exe's RTTI
//	(.?AVtUpdatePreparedMissionRequest@nStoredProcedureArguments@@), whose base is
//	nSwitch::tRequestWithResponse. Vftable 0x007b14e4: the scalar deleting destructor
//	0x005519c8, StreamOut 0x0054f76c (shared with tMetaMapDescStore), StreamIn 0x00551a84,
//	then the base's slots. Constructors 0x0055198d and 0x00551a19, destructor 0x005519e4.
//
#if !defined( nStoredProcedureArguments__tUpdatePreparedMissionRequest_h )
#define nStoredProcedureArguments__tUpdatePreparedMissionRequest_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tUpdatePreparedMissionRequest : public nSwitch::tRequestWithResponse
{
public:
	class tDataBase
	{
	public:
		virtual void fn_base();
		int fBase;
	};

	// HYPOTHESIS: the streamed member has a leading 8-byte base before its tStreamable, the
	// layout of a nDatabase::tDatabaseObject; its class and size are not recovered.
	class tData : public tDataBase, public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
		char pad[4];
	};

	// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are not
	// recovered.
	tUpdatePreparedMissionRequest();
	virtual ~tUpdatePreparedMissionRequest();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void vfunction3( nDataStore::tInput& input );
	tData fData;
}; }

// HYPOTHESIS: the size, as far as the member's known part reaches.
typedef char nStoredProcedureArguments_tUpdatePreparedMissionRequest_size_is_0x30[ sizeof( nStoredProcedureArguments::tUpdatePreparedMissionRequest ) == 0x30 ? 1 : -1 ];

#endif
