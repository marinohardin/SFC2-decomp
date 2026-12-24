//	nStoredProcedureArguments__tClearMissionEvent.h
//
//	Name from the exe's RTTI (.?AVtClearMissionEvent@nStoredProcedureArguments@@).
//
#if !defined( nStoredProcedureArguments__tClearMissionEvent_h )
#define nStoredProcedureArguments__tClearMissionEvent_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the constructor builds a tID at +0x0c; later members are not recovered.
namespace nStoredProcedureArguments { class tClearMissionEvent : public nDataStore::tStreamable
	{
	public:
		tClearMissionEvent();
		// 0x005506ac takes the ID by value (0x10 bytes, destroyed by the callee).
		tClearMissionEvent( nDatabase::tID id );
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		nDatabase::tID field_0c;
	};
}

#endif
