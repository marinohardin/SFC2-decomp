// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterMedals.cpp
// Functions: 0x00594529 to 0x00594545, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterMedalsRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterMedals : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterMedals();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterMedalsRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x00594529
// FUNCTION: STARFLEETOP 0x00594545
nAsyncCharacterProcedures::tGetCharacterMedals::~tGetCharacterMedals()
{
}
