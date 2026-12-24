// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterRank.cpp
// Functions: 0x0059504c to 0x00595068, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterRankRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterRank : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterRank();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterRankRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x0059504c
// FUNCTION: STARFLEETOP 0x00595068
nAsyncCharacterProcedures::tGetCharacterRank::~tGetCharacterRank()
{
}
