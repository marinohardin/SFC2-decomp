//	nStoredProcedureArguments__tVerifyClientRequest.h
//
//	The verify client request (RTTI; vftable 0x007b1e9c) and its response (vftable
//	0x007b4834). The request's constructors are 0x0055f96f and 0x0055f9fe; its
//	members are declared from its StreamOut 0x0055fc09.
//
#if !defined( nStoredProcedureArguments__tVerifyClientRequest_h )
#define nStoredProcedureArguments__tVerifyClientRequest_h

#pragma once

#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tVerification.h"
#include "unsorted/tClientCharacter.h"

namespace nStoredProcedureArguments
{
	class tVerifyClientRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tVerifyClientRequest();
		// HYPOTHESIS: the arguments' meanings are not recovered.
		tVerifyClientRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tVerification& param_3, std::string param_4, const tClientCharacter& param_5, const std::string& param_6 );
		virtual ~tVerifyClientRequest();
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the types of m18 and m44c, from their sizes (0x424 and 0xf8, the distances
		// between the members StreamOut 0x0055fc09 streams); the names are not recovered.
		tVerification m18;
		std::string m43c;
		tClientCharacter m44c;
		std::string m544;

	public:
		class tVerifyClientRequestResponse : public tDateAndTime
		{
		public:
			~tVerifyClientRequestResponse();
			void vfunction2( nDataStore::tOutput& output ) const;
			std::string fn_0055f939() const;
			void vfunction3( nDataStore::tInput& input );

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
