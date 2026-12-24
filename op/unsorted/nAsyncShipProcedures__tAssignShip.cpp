// Unit:      unsorted/nAsyncShipProcedures__tAssignShip.cpp
// Functions: 0x0058696f to 0x0058696f, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tRequestAssignShip.h"

// HYPOTHESIS: only what the destructor needs is declared: the request at +0x44.
namespace nAsyncShipProcedures { class tAssignShip : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tAssignShip();

	protected:
		nStoredProcedureArguments::tRequestAssignShip field_44;
	};
}

// FUNCTION: STARFLEETOP 0x0058696f
nAsyncShipProcedures::tAssignShip::~tAssignShip()
{
}
