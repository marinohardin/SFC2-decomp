// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterShipIDs.cpp
// Functions: 0x00595960 to 0x0059597c, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterShipIDs : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterShipIDs();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterShipIDsRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x00595960
// FUNCTION: STARFLEETOP 0x0059597c
nAsyncCharacterProcedures::tGetCharacterShipIDs::~tGetCharacterShipIDs()
{
}
