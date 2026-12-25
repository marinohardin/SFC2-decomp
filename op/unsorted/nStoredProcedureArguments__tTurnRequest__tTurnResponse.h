//	nStoredProcedureArguments__tTurnRequest__tTurnResponse.h
//
//	The response to a turn request: the tResponse base (0x10 bytes) and the campaign info.
//
#if !defined( nStoredProcedureArguments__tTurnRequest__tTurnResponse_h )
#define nStoredProcedureArguments__tTurnRequest__tTurnResponse_h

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

#endif
