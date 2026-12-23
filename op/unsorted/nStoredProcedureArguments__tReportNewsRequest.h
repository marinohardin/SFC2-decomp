//	nStoredProcedureArguments__tReportNewsRequest.h
//
//	Name from the exe's RTTI (tReportNewsRequest, derived from nSwitch::tRequestWithResponse).
//
#if !defined( nStoredProcedureArguments__tReportNewsRequest_h )
#define nStoredProcedureArguments__tReportNewsRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tNewsStory.h"

// HYPOTHESIS: only what the destructors need is declared: the response's member at +0x10.
namespace nStoredProcedureArguments { class tReportNewsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		virtual ~tReportNewsRequest();
		// Declared so that the class is not abstract: tStreamable's StreamIn is pure.
		virtual void StreamIn( nDataStore::tInput& input );

		class tReportNewsRequestResponse;
	};
}

namespace nStoredProcedureArguments { class tReportNewsRequest::tReportNewsRequestResponse : public nSwitch::tResponse
	{
	public:
		tReportNewsRequestResponse();
		tNewsStory field_10;
	};
}

#endif
