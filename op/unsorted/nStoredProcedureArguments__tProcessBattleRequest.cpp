//	nStoredProcedureArguments__tProcessBattleRequest.cpp
//
//	Name from the exe's RTTI (.?AVtProcessBattleRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tProcessBattleRequest.cpp
// Functions: 0x0054e6d7 to 0x0054e84a, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tHexPoint.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tProcessBattleRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tProcessBattleRequest();
		virtual ~tProcessBattleRequest();

	protected:
		// HYPOTHESIS: a map position, from the tHexPoint destroyed at +0x18.
		tHexPoint field_18;
	};

}

// FUNCTION: STARFLEETOP 0x0054e782
nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054e7b9
nStoredProcedureArguments::tProcessBattleRequest::~tProcessBattleRequest()
{
}
