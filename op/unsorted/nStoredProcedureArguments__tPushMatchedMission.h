//	nStoredProcedureArguments__tPushMatchedMission.h
//
//	Name from the exe's RTTI (.?AVtPushMatchedMission@nStoredProcedureArguments@@), base
//	nSwitch::tRequestWithResponse, vtable 0x007b1464. Its response is defined in
//	unsorted/nStoredProcedureArguments__tPushMatchedMission__tResponse.cpp.
//
#if !defined( nStoredProcedureArguments__tPushMatchedMission_h )
#define nStoredProcedureArguments__tPushMatchedMission_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMatchedMission.h"

namespace nStoredProcedureArguments { class tPushMatchedMission : public nSwitch::tRequestWithResponse
	{
	public:
		// Defined below by its qualified name: many classes declare a tResponse.
		class tResponse;

		// Constructors 0x00551023, 0x005510b5 and 0x005ec09e (the implicit copy) and destructor
		// 0x00551080 (RTTI rows). 0x005510b5 takes the mission by value and the long at +0x14c.
		tPushMatchedMission();
		tPushMatchedMission( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, tMatchedMission param_3, long param_4 );
		// The destructor is implicit: 0x00551080 stores no vtable pointer.

		// Slot 2 (0x00551138), the StreamIn slot that nSwitch::tRequestWithResponse still calls
		// vfunction3: it streams m_18 in through the tStreamable operator>>, then, at object
		// version 1, the long at +0x14c, which version 0 sets to 30000.
		virtual void vfunction3( nDataStore::tInput& input );
		// HYPOTHESIS: the original has only the one slot-2 override (vfunction3 here, because the
		// base names it so); this declaration keeps the class instantiable (0x005ebfbe builds one)
		// until the base declares tStreamable's StreamIn.
		virtual void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: a tMatchedMission, from its size alone.
		tMatchedMission m_18;
		long field_14c;
	};
};

// Name from the exe's RTTI. Not derived from nSwitch::tResponse: the constructor calls
// tStreamable's directly.
class nStoredProcedureArguments::tPushMatchedMission::tResponse : public nDataStore::tStreamable
	{
	public:
		tResponse();
		tResponse( tSmartPtr<tObject_005d3679> address, int32 a2, int32 a3, bool a4, nDatabase::tID id );
		// The destructor is the compiler's own; the original's deleting destructor is
		// written out in the response's unit.
		tResponse* scalar_deleting_destructor( unsigned char flags );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		bool m_0c;
		tSmartPtr<tObject_005d3679> m_10;
		int32 m_14;
		nDatabase::tID m_18;
	};

// HYPOTHESIS: 0x150 from 0x00551138's accesses only; no allocation or frame confirms it.
typedef char nStoredProcedureArguments_tPushMatchedMission_size_is_0x150[ sizeof( nStoredProcedureArguments::tPushMatchedMission ) == 0x150 ? 1 : -1 ];

#endif
