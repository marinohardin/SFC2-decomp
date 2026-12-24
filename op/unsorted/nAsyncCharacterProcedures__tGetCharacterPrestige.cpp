// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterPrestige.cpp
// Functions: 0x00594d8a to 0x00594da6, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterPrestige : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterPrestige();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterPrestigeRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x00594d8a
// FUNCTION: STARFLEETOP 0x00594da6
nAsyncCharacterProcedures::tGetCharacterPrestige::~tGetCharacterPrestige()
{
}
