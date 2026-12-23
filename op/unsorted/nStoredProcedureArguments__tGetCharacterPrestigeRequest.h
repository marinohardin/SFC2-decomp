//	nStoredProcedureArguments__tGetCharacterPrestigeRequest.h
//
//	Name from the exe's RTTI (.?AVtGetCharacterPrestigeRequest@nStoredProcedureArguments@@).
//
#if !defined( nStoredProcedureArguments__tGetCharacterPrestigeRequest_h )
#define nStoredProcedureArguments__tGetCharacterPrestigeRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tGetCharacterPrestigeRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tGetCharacterPrestigeRequest();
		// HYPOTHESIS: the parameter names, and the types, as
		// tGetCharacterOpenBidShipIDsRequest takes them.
		tGetCharacterPrestigeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the identifier the constructor is given.
		nDatabase::tID field_18;
	};

}

#endif
