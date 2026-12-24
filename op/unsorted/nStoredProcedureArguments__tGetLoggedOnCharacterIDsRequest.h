//	nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest.h
//
//	Names from the exe's RTTI: the request and its response. The response's functions are in
//	unsorted/nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest__tGetLoggedOnCharacterIDsRequestResponse.cpp.
//
#if !defined( nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest_h )
#define nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Common/Database/DatabaseID.h"
#include <vector>

// Vftable 0x007b1824. The constructors are 0x00554e62 and 0x00554ed8, the destructor
// (0x00554eee) stores the vtable pointer. The two stream functions are shared with
// tMetaMapDescRequest (0x0054cc7f, 0x0055532d), which streams its byte at +0x18 as a flag.
namespace nStoredProcedureArguments { class tGetLoggedOnCharacterIDsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetLoggedOnCharacterIDsRequestResponse;

		tGetLoggedOnCharacterIDsRequest();
		// HYPOTHESIS: the third argument's meaning; 0x00554e62 stores the byte at +0x18.
		tGetLoggedOnCharacterIDsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool param_3 );
		virtual ~tGetLoggedOnCharacterIDsRequest();
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		bool field_18;
	};

}

// HYPOTHESIS: 0x1c, the end of the last member the constructors write; no allocation confirms it.
typedef char nStoredProcedureArguments_tGetLoggedOnCharacterIDsRequest_size_is_0x1c[ sizeof( nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest ) == 0x1c ? 1 : -1 ];

namespace nStoredProcedureArguments { class tGetLoggedOnCharacterIDsRequest::tGetLoggedOnCharacterIDsRequestResponse : public nSwitch::tResponse
	{
	public:
		tGetLoggedOnCharacterIDsRequestResponse();
		// The destructor is the implicit one: 0x00554e2d stores no vftable.

	protected:
		std::vector< nDatabase::tID > m_10;
	};

}

// HYPOTHESIS: the size follows from the member; no allocation confirms it.
typedef char nStoredProcedureArguments_tGetLoggedOnCharacterIDsRequest_tGetLoggedOnCharacterIDsRequestResponse_size_is_0x20[ sizeof( nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest::tGetLoggedOnCharacterIDsRequestResponse ) == 0x20 ? 1 : -1 ];

#endif
