//	nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse.h
//
//	The response of tKillCharactersRequest (constructor 0x0055536f).
//
#if !defined( nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse_h )
#define nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse_h

#include <vector>
#include "Common/Database/DatabaseID.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: only the member at +0x10, which the destructor destroys, is declared.
namespace nStoredProcedureArguments { class tKillCharactersRequest::tKillCharactersResponse : public nSwitch::tResponse
	{
	public:
		// HYPOTHESIS: passed on to tResponse's constructor.
		tKillCharactersResponse( int32 param_1 );

		std::vector<nDatabase::tID> field_10;
	};
}

#endif
