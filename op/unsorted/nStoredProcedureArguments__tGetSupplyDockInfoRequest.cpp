//	nStoredProcedureArguments__tGetSupplyDockInfoRequest.cpp
//
//	Name from the exe's RTTI (.?AVtGetSupplyDockInfoRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest.cpp
// Functions: 0x00558dfd to 0x00558ec7, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tGetSupplyDockInfoRequest : public nSwitch::tRequestWithResponse
	{
	public:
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

// FUNCTION: STARFLEETOP 0x00558dfd
nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoRequest()
{
}

// FUNCTION: STARFLEETOP 0x00558e50
nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}

// FUNCTION: STARFLEETOP 0x00558ec7
nStoredProcedureArguments::tGetSupplyDockInfoRequest::~tGetSupplyDockInfoRequest()
{
}
