//	nStoredProcedureArguments__tVerifyClientRequest.h
//
//	The verify client request (RTTI; vftable 0x007b1e9c) and its response (vftable
//	0x007b4834). Only the response's members are declared: the request's constructors
//	0x0055f96f and 0x0055f9fe are not yet read, and its StreamOut 0x0055fc09 and StreamIn
//	0x0055fc53 show members at +0x14, +0x260, +0x270 and +0x368 whose types are not known.
//
#if !defined( nStoredProcedureArguments__tVerifyClientRequest_h )
#define nStoredProcedureArguments__tVerifyClientRequest_h

#pragma once

#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreOutput.h"

namespace nStoredProcedureArguments
{
	class tVerifyClientRequest
	{
	public:
		class tVerifyClientRequestResponse : public tDateAndTime
		{
		public:
			~tVerifyClientRequestResponse();
			void vfunction2( nDataStore::tOutput& output ) const;
			std::string fn_0055f939() const;

		protected:
			int32u m10;	// HYPOTHESIS: unsigned 32-bit value written by the 0x00535919 write
			std::string m14;
		};
	};
}

// HYPOTHESIS: 0x24 from the members 0x0055f8ea streams (tDateAndTime is 0x10); no constructor
// confirms that nothing follows m14.
typedef char nStoredProcedureArguments_tVerifyClientRequestResponse_size_is_0x24[ sizeof( nStoredProcedureArguments::tVerifyClientRequest::tVerifyClientRequestResponse ) == 0x24 ? 1 : -1 ];

#endif
