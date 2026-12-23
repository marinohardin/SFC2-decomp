//	nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h
//
//	Name from the exe's RTTI (tGetNearbyLoggedOnCharactersRequest, derived from nSwitch::tRequestWithResponse).
//
#if !defined( nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest_h )
#define nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tServCharacter.h"

namespace nStoredProcedureArguments { class tGetNearbyLoggedOnCharactersRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetNearbyLoggedOnCharactersRequestResponse;

		tGetNearbyLoggedOnCharactersRequest();
		// HYPOTHESIS: the last three arguments' types; the stream functions write the two dwords
		// through the four-byte operator the exe shares between types.
		tGetNearbyLoggedOnCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tServCharacter& character, int32 param_4, bool param_5, int32 param_6 );
		virtual ~tGetNearbyLoggedOnCharactersRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		tServCharacter field_18;
		int32 field_178;
		int32 field_17c;
		bool field_180;
	};
}

#endif
