//	nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest__tGetNearbyLoggedOnCharactersRequestResponse.h
//
//	Name from the exe's RTTI. Its functions are in the unit of the same name.
//
#if !defined( nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest__tGetNearbyLoggedOnCharactersRequestResponse_h )
#define nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest__tGetNearbyLoggedOnCharactersRequestResponse_h

#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tServCharacter.h"
#include <vector>

namespace nStoredProcedureArguments { class tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse : public nSwitch::tResponse
	{
	public:
		tGetNearbyLoggedOnCharactersRequestResponse();
		// The destructor is the implicit one: 0x00554f66 stores no vftable.

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		std::vector< tServCharacter > m_10;
		// HYPOTHESIS: the type and meaning; 0x00554f1e zeroes +0x20.
		int32 m_20;
	};

}

#endif
