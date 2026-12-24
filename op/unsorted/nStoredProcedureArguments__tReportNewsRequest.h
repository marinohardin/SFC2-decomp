//	nStoredProcedureArguments__tReportNewsRequest.h
//
//	Name from the exe's RTTI (tReportNewsRequest, derived from nSwitch::tRequestWithResponse).
//
#if !defined( nStoredProcedureArguments__tReportNewsRequest_h )
#define nStoredProcedureArguments__tReportNewsRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tNewsStory.h"

namespace nStoredProcedureArguments { class tReportNewsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tReportNewsRequestResponse;

		tReportNewsRequest();
		tReportNewsRequest( const tNewsStory& story );
		tReportNewsRequest( const tNewsStory& story, tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_3 );
		virtual ~tReportNewsRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		tNewsStory field_18;
		// HYPOTHESIS: whether a reply is wanted: set by the constructor that takes the reply
		// address, and the base is streamed only while it is set.
		bool field_98;
	};
}

namespace nStoredProcedureArguments { class tReportNewsRequest::tReportNewsRequestResponse : public nSwitch::tResponse
	{
	public:
		tReportNewsRequestResponse();
		tReportNewsRequestResponse( const tNewsStory& story );
		tNewsStory field_10;
	};
}

#endif
