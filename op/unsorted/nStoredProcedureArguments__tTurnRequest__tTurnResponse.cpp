// Unit:      unsorted/nStoredProcedureArguments__tTurnRequest__tTurnResponse.cpp

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: the request is declared nowhere else; only its nested response is needed.
namespace nStoredProcedureArguments { class tTurnRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tTurnResponse;
	};

}

namespace nStoredProcedureArguments { class tTurnRequest::tTurnResponse : public nSwitch::tResponse
	{
	public:
		tTurnResponse();
		// The destructor is the implicit one: 0x0054f5a6 stores no vftable.

	protected:
		tCampaignInfo m_10;
	};

}

// FUNCTION: STARFLEETOP 0x0054f551
nStoredProcedureArguments::tTurnRequest::tTurnResponse::tTurnResponse()
	: tResponse( 0 )
{
}

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054f5a6 ??1tTurnResponse@tTurnRequest@nStoredProcedureArguments@@UAE@XZ
