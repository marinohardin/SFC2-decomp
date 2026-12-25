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
		// Slots 1 and 2 of the vftable (0x007b15ac), folded with tAllMetaMapHexesRequest's
		// (0x0055f8b1, 0x0055f8bd).
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
	};
}

#endif
