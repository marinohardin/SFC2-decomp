//	nStoredProcedureArguments__tScrapShipsRequest.h
//
//	nStoredProcedureArguments::tScrapShipsRequest, the economy server's request to scrap old
//	ships. Name from the exe's RTTI (.?AVtScrapShipsRequest@nStoredProcedureArguments@@, derived
//	from nSwitch::tRequestWithResponse); its vtable is 0x007b1a3c. Its response,
//	tScrapShipsRequest::tScrapShipsResponse, is in
//	nStoredProcedureArguments__tScrapShipsRequest__tScrapShipsResponse.h.

#if !defined( nStoredProcedureArguments__tScrapShipsRequest_h )
#define nStoredProcedureArguments__tScrapShipsRequest_h

#include "Common/BaseTypes.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tScrapShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tScrapShipsResponse;

		// 0x0055771c calls tRequestWithResponse's constructor without arguments and sets +0x1c to 1.
		tScrapShipsRequest();
		tScrapShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress );
		// 0x0055773a returns with ret 8 and passes its second argument on to
		// tRequestWithResponse( tSmartPtr<nSwitch::tAddress>, long ) (0x00716370).
		tScrapShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		// The destructor is the implicit one; its deleting destructor (0x0054cbd3) is a body the
		// linker shares with other requests.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: 0x005a71c4 stores the relay's value through the result.
		int32& fn_0055e877();

		// HYPOTHESIS: the size is the stack frame's of 0x005a71c4; member names are not recovered.
		int32 field_18;
		// The default constructor sets it to 1.
		int32 field_1c;
	};
}

typedef char nStoredProcedureArguments_tScrapShipsRequest_size_is_0x20[ sizeof( nStoredProcedureArguments::tScrapShipsRequest ) == 0x20 ? 1 : -1 ];

#endif
