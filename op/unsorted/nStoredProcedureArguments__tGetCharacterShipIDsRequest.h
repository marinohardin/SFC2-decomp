//	nStoredProcedureArguments__tGetCharacterShipIDsRequest.h
//
//	Name from the exe's RTTI (.?AVtGetCharacterShipIDsRequest@nStoredProcedureArguments@@).
//
#if !defined( nStoredProcedureArguments__tGetCharacterShipIDsRequest_h )
#define nStoredProcedureArguments__tGetCharacterShipIDsRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tGetCharacterShipIDsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetCharacterShipIDsResponse;

		tGetCharacterShipIDsRequest();
		// HYPOTHESIS: the parameter names, and the types, as
		// tGetCharacterOpenBidShipIDsRequest takes them.
		tGetCharacterShipIDsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the identifier the constructor is given.
		nDatabase::tID field_18;
	};

}

#endif
