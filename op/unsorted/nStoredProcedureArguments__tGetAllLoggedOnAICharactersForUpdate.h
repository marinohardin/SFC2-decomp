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

		// HYPOTHESIS: its own overrides, as the other requests declare them; the class is not
		// abstract, since 0x0059655f holds one as a local.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );
	};
}

#endif
