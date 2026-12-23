//	nStoredProcedureArguments__tTurnRequest.h
//
//	Name from the exe's RTTI (tTurnRequest, derived from nSwitch::tRequestWithResponse).
//
#if !defined( nStoredProcedureArguments__tTurnRequest_h )
#define nStoredProcedureArguments__tTurnRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tCampaignInfo.h"

namespace nStoredProcedureArguments { class tTurnRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tTurnResponse;

		tTurnRequest();
		tTurnRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		tTurnRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tCampaignInfo& info );
		// The destructor is the implicit one: 0x0054f66c stores no vftable.

		tCampaignInfo field_18;
	};
}

#endif
