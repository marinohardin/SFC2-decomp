// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs.cpp
// Functions: 0x005947eb to 0x00594807, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterOpenBidShipIDs : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterOpenBidShipIDs();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x005947eb
// FUNCTION: STARFLEETOP 0x00594807
nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs::~tGetCharacterOpenBidShipIDs()
{
}
