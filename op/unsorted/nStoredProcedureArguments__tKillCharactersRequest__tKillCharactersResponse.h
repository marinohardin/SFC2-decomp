//	nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse.h
//
//	The response of the request that kills characters. Its functions are in the .cpp of the
//	same name.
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
