//	nStoredProcedureArguments__tGetSupplyDockInfoRequest.h: the supply dock request and its response.
// Evidence:  name from the exe's RTTI (.?AVtGetSupplyDockInfoRequest@nStoredProcedureArguments@@)

#ifndef nStoredProcedureArguments__tGetSupplyDockInfoRequest_h
#define nStoredProcedureArguments__tGetSupplyDockInfoRequest_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tSupplyDockInfo.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tGetSupplyDockInfoRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetSupplyDockInfoResponse;

		tGetSupplyDockInfoRequest();
		// HYPOTHESIS: the parameter names, and the types, as
		// tGetCharacterOpenBidShipIDsRequest takes them.
		tGetSupplyDockInfoRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id );
		virtual ~tGetSupplyDockInfoRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the identifier the constructor is given.
		nDatabase::tID field_18;
	};

}

// HYPOTHESIS: only what its destructor needs is declared: the member at +0x10.
namespace nStoredProcedureArguments { class tGetSupplyDockInfoRequest::tGetSupplyDockInfoResponse : public nSwitch::tResponse
	{
	public:
		tGetSupplyDockInfoResponse();
		tSupplyDockInfo field_10;
	};
}

#endif // nStoredProcedureArguments__tGetSupplyDockInfoRequest_h
