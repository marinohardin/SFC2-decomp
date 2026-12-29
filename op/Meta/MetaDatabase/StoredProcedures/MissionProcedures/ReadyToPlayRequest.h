//	ReadyToPlayRequest.h
//
//	Name from the exe's RTTI (.?AVtReadyToPlayRequest@nStoredProcedureArguments@@). Its StreamIn
//	slot and its response are defined in ReadyToPlayRequest.cpp, the response class declared in
//	unsorted/nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h.
//
#if !defined( ReadyToPlayRequest_h )
#define ReadyToPlayRequest_h

#pragma once

#include <vector>
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tMissionProfile.h"

// HYPOTHESIS: the members are reconstructed from 0x005517de's accesses only. fB is a vector of
// tIDs: the implicit destructor 0x00551710 calls ~vector<tID> (0x0053d691) on it.
namespace nStoredProcedureArguments { class tReadyToPlayRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tResponse;

		tReadyToPlayRequest();
		tReadyToPlayRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32u a, const std::vector< nDatabase::tID >& b );

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );
		// HYPOTHESIS: the original has only the one slot-2 override (vfunction3 here, because the
		// base names it so); this declaration keeps the class instantiable (0x005ec491 builds one)
		// until the base declares tStreamable's StreamIn.
		virtual void StreamIn( nDataStore::tInput& input );

		int32u fA;
		std::vector< nDatabase::tID > fB;
	};
}

// FUNCTION: STARFLEETOP 0x005517b6
inline void nStoredProcedureArguments::tReadyToPlayRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	// HYPOTHESIS: fB has the layout of fn_0042b0fd_owner, the type 0x0053d6fe takes.
	fn_0053d6fe( output << fA, (const fn_0042b0fd_owner&)fB );
}

// HYPOTHESIS: 0x18 for the base, then the two members 0x005517de reads; no allocation or frame
// confirms the size yet.
typedef char nStoredProcedureArguments_tReadyToPlayRequest_size_is_0x2c[ sizeof( nStoredProcedureArguments::tReadyToPlayRequest ) == 0x2c ? 1 : -1 ];

#endif
