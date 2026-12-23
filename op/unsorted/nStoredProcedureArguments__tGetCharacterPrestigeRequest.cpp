//	nStoredProcedureArguments__tGetCharacterPrestigeRequest.cpp
//
//	Name from the exe's RTTI (.?AVtGetCharacterPrestigeRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest.cpp
// Functions: 0x005532ec to 0x00553374, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tGetCharacterPrestigeRequest : public nSwitch::tRequestWithResponse
	{
	public:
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

// FUNCTION: STARFLEETOP 0x00553374
nStoredProcedureArguments::tGetCharacterPrestigeRequest::tGetCharacterPrestigeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}
