//	nStoredProcedureArguments__tSetPreparedMissionsIDRequest__tSetPreparedMissionsIDResponse.h
//
//	Name from the exe's RTTI. Its functions are in the unit of the same name.
//
#if !defined( nStoredProcedureArguments__tSetPreparedMissionsIDRequest__tSetPreparedMissionsIDResponse_h )
#define nStoredProcedureArguments__tSetPreparedMissionsIDRequest__tSetPreparedMissionsIDResponse_h

#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: only the member at +0x10, which the destructor destroys, is declared.
namespace nStoredProcedureArguments { class tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDResponse : public nSwitch::tResponse
	{
	public:
		tSetPreparedMissionsIDResponse();
		nDatabase::tID field_10;
	};
}

#endif
