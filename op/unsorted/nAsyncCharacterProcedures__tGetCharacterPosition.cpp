// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterPosition.cpp
// Functions: 0x00594ab9 to 0x00594ad5, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterPosition : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterPosition();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterPositionRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x00594ab9
// FUNCTION: STARFLEETOP 0x00594ad5
nAsyncCharacterProcedures::tGetCharacterPosition::~tGetCharacterPosition()
{
}
