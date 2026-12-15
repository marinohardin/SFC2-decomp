//	ReadyToPlayRequest.h
//
//	Name from the exe's RTTI (.?AVtReadyToPlayRequest@nStoredProcedureArguments@@). Its StreamIn
//	slot is defined in ReadyToPlayRequest.cpp, its response in
//	unsorted/nStoredProcedureArguments__tReadyToPlayRequest__tResponse.cpp.
//
#if !defined( ReadyToPlayRequest_h )
#define ReadyToPlayRequest_h

#pragma once

#include <vector>
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tMissionProfile.h"

// HYPOTHESIS: the members are reconstructed from 0x005517de's accesses only; its second read
// calls the vector operator>> emitted at 0x0053d754 among tMissionProfile's code.
namespace nStoredProcedureArguments { class tReadyToPlayRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tResponse;

		tReadyToPlayRequest();

		virtual void vfunction3( nDataStore::tInput& input );

		int32u fA;
		std::vector< tMissionProfile::tMissionInfo > fB;
	};
}

// HYPOTHESIS: 0x18 for the base, then the two members 0x005517de reads; no allocation or frame
// confirms the size yet.
typedef char nStoredProcedureArguments_tReadyToPlayRequest_size_is_0x2c[ sizeof( nStoredProcedureArguments::tReadyToPlayRequest ) == 0x2c ? 1 : -1 ];

#endif
