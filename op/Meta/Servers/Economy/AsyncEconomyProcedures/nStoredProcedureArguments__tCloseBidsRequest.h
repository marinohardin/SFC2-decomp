//	nStoredProcedureArguments__tCloseBidsRequest.h
//
//	nStoredProcedureArguments::tCloseBidsRequest, the economy server's request to close the
//	auction's bids. Name from the exe's RTTI (.?AVtCloseBidsRequest@nStoredProcedureArguments@@,
//	derived from nSwitch::tRequestWithResponse); its vtable is 0x007b19cc.

#if !defined( nStoredProcedureArguments__tCloseBidsRequest_h )
#define nStoredProcedureArguments__tCloseBidsRequest_h

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tCloseBidsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tCloseBidsResponse;

		// 0x00556710 calls tRequestWithResponse's constructor without arguments and sets the vtable.
		tCloseBidsRequest();
		tCloseBidsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		// The destructor is the implicit one.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
	};
}

// No member of its own: the default constructor (0x00556710) writes none.
typedef char nStoredProcedureArguments_tCloseBidsRequest_size_is_0x18[ sizeof( nStoredProcedureArguments::tCloseBidsRequest ) == 0x18 ? 1 : -1 ];

#endif
