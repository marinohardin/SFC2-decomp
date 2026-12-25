// Unit:      unsorted/nStoredProcedureArguments__tTurnRequest__tTurnResponse.cpp

#include "unsorted/nStoredProcedureArguments__tTurnRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tCampaignInfo.h"

namespace nStoredProcedureArguments { class tTurnRequest::tTurnResponse : public nSwitch::tResponse
	{
	public:
		tTurnResponse();
		tTurnResponse( const tCampaignInfo& info );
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

// FUNCTION: STARFLEETOP 0x0054f58a ??_GtTurnResponse@tTurnRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054f5a6 ??1tTurnResponse@tTurnRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054f5db
nStoredProcedureArguments::tTurnRequest::tTurnResponse::tTurnResponse( const tCampaignInfo& info )
	: tResponse( 0 )
	, m_10( info )
{
}
