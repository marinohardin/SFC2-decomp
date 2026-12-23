// Unit:      unsorted/nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest__tGetLoggedOnCharacterIDsRequestResponse.cpp

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Common/Database/DatabaseID.h"
#include <vector>

// HYPOTHESIS: the request is declared nowhere else; only its nested response is needed.
namespace nStoredProcedureArguments { class tGetLoggedOnCharacterIDsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetLoggedOnCharacterIDsRequestResponse;
	};

}

namespace nStoredProcedureArguments { class tGetLoggedOnCharacterIDsRequest::tGetLoggedOnCharacterIDsRequestResponse : public nSwitch::tResponse
	{
	public:
		tGetLoggedOnCharacterIDsRequestResponse();
		// The destructor is the implicit one: 0x00554e2d stores no vftable.

	protected:
		std::vector< nDatabase::tID > m_10;
	};

}

// FUNCTION: STARFLEETOP 0x00554de8
nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest::tGetLoggedOnCharacterIDsRequestResponse::tGetLoggedOnCharacterIDsRequestResponse()
	: tResponse( 0 )
{
}

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00554e2d ??1tGetLoggedOnCharacterIDsRequestResponse@tGetLoggedOnCharacterIDsRequest@nStoredProcedureArguments@@UAE@XZ
