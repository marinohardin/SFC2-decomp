// Unit:      unsorted/nAsyncShipProcedures__tGetShips.cpp
// Functions: 0x005878ff to 0x005878ff, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"

// HYPOTHESIS: only what the destructor needs is declared: the request at +0x44.
namespace nAsyncShipProcedures { class tGetShips : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetShips();

	protected:
		nStoredProcedureArguments::tGetShipsRequest field_44;
	};
}

// FUNCTION: STARFLEETOP 0x005878ff
nAsyncShipProcedures::tGetShips::~tGetShips()
{
}
