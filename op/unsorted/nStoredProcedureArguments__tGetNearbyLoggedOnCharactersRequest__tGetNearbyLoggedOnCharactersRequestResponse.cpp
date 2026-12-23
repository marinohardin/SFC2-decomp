// Unit:      unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest__tGetNearbyLoggedOnCharactersRequestResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tServCharacter.h"
#include <vector>

namespace nStoredProcedureArguments { class tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse : public nSwitch::tResponse
	{
	public:
		tGetNearbyLoggedOnCharactersRequestResponse();
		// The destructor is the implicit one: 0x00554f66 stores no vftable.

	protected:
		std::vector< tServCharacter > m_10;
		// HYPOTHESIS: the type and meaning; 0x00554f1e zeroes +0x20.
		int32 m_20;
	};

}

// FUNCTION: STARFLEETOP 0x00554f1e
nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse::tGetNearbyLoggedOnCharactersRequestResponse()
	: tResponse( 0 ),
	  m_20( 0 )
{
}

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00554f66 ??1tGetNearbyLoggedOnCharactersRequestResponse@tGetNearbyLoggedOnCharactersRequest@nStoredProcedureArguments@@UAE@XZ
