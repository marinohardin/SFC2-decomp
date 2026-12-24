//	nStoredProcedureArguments__tCampaignInfoRequest.h
//
//	Names from the exe's RTTI: the request (vftable 0x007b1eec, constructors 0x0055febf and
//	0x0055feed, destructor 0x0055ff41) and its response (vftable 0x007b2cc8, destructor
//	0x00573e1c; the constructor is expanded at 0x00573cc3, 0x0057be8d, 0x00588482,
//	0x005a6dd4, 0x005d1413 and 0x005d162d).
//
#if !defined( nStoredProcedureArguments__tCampaignInfoRequest_h )
#define nStoredProcedureArguments__tCampaignInfoRequest_h

#pragma once

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tCampaignInfo.h"

namespace nStoredProcedureArguments
{

	// The request's stream slots are 0x0055f8b1 and 0x0055f8bd, shared with
	// tAllMetaMapHexesRequest, so it adds no members of its own.
	class tCampaignInfoRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// The response's stream slots are 0x0055cdcd and 0x0055cdf5, shared with
		// tGetPoliticalTensionMatrixResponse: tResponse's, then the object at +0x10, reached
		// through a base at +8 of it.
		class tCampaignInfoResponse : public nSwitch::tResponse
		{
		public:
			// Expanded wherever a response is made. The destructor is the compiler's own:
			// 0x00573cc3 stores no vftable where it destroys one.
			tCampaignInfoResponse() : nSwitch::tResponse( 0 ) {}

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			tCampaignInfo m_10;
		};

		tCampaignInfoRequest();
		virtual ~tCampaignInfoRequest();	// 0x0055ff41
		tCampaignInfoRequest* scalar_deleting_destructor( unsigned char flags );
		tCampaignInfoRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );
	};

};

// HYPOTHESIS: 0x178 from tResponse (0x10) and tCampaignInfo (0x168); no constructor read yet
// confirms it.
typedef char nStoredProcedureArguments_tCampaignInfoResponse_size_is_0x178[ sizeof( nStoredProcedureArguments::tCampaignInfoRequest::tCampaignInfoResponse ) == 0x178 ? 1 : -1 ];

#endif
