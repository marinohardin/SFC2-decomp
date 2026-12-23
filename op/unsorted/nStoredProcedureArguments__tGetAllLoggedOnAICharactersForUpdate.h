//	nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate.h
//
//	Name from the exe's RTTI (tGetAllLoggedOnAICharactersForUpdate, derived from nSwitch::tRequestWithResponse).
//
#if !defined( nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate_h )
#define nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate_h

#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tGetAllLoggedOnAICharactersForUpdate : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetAllLoggedOnAICharactersForUpdateResponse;

		tGetAllLoggedOnAICharactersForUpdate();
		tGetAllLoggedOnAICharactersForUpdate( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		virtual ~tGetAllLoggedOnAICharactersForUpdate();
	};
}

#endif
