//	nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h: the response to the
//	ReadyToPlay stored procedure.
// Evidence:  class (RTTI .?AVtResponse@tReadyToPlayRequest@nStoredProcedureArguments@@, base
//            nDataStore::tStreamable, vtable 0x007b149c; original file unknown)

#ifndef nStoredProcedureArguments__tReadyToPlayRequest__tResponse_h
#define nStoredProcedureArguments__tReadyToPlayRequest__tResponse_h 1

#include <stddef.h>
#include <string>
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tMissionCompleteResults.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"

	// Name from the exe's RTTI. Not derived from nSwitch::tResponse: the constructor calls
	// tStreamable's directly. Defined outside tReadyToPlayRequest so that the manifest reads the
	// qualified name; the namespace opens on the class's line so that the manifest qualifies it.
namespace nStoredProcedureArguments { class tReadyToPlayRequest::tResponse : public nDataStore::tStreamable
	{
	public:
		tResponse();
		// 0x005514e6 (ret 0x54): the first argument is stored at +0x30, the others at +0x0c,
		// +0x1c and +0x2c.
		tResponse( tMissionCompleteResults param_1, nDatabase::tID param_2, std::string param_3, bool param_4 );
		// The destructor is the compiler's own (0x00551494); the original's deleting
		// destructor is written out in the response's unit.
		tResponse* scalar_deleting_destructor( unsigned char flags );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: a member of tResponse, from the offsets it reads; no symbol names it.
		void fn_00551605();

		nDatabase::tID m_0c;
		std::string m_1c;
		bool m_2c;
		tMissionCompleteResults m_30;
	};
};

// The members' offsets: StreamOut and StreamIn (0x00551641, 0x0055168a) reach +0x0c, +0x1c,
// +0x2c and +0x30 in this order.
typedef char tReadyToPlayRequest_tResponse_m_30_is_at_0x30[offsetof(nStoredProcedureArguments::tReadyToPlayRequest::tResponse, m_30) == 0x30 ? 1 : -1];

#endif	// nStoredProcedureArguments__tReadyToPlayRequest__tResponse_h
