// Unit:      unsorted/nAsyncShipProcedures__tScrapShips.cpp
// Functions: 0x00588de8 to 0x00588de8, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x48, after four
// bytes of which nothing is known here. The member is taken to be the scrap ships request,
// whose implicit destructor inlines to the call of ~tRequestWithResponse.
namespace nAsyncShipProcedures { class tScrapShips : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tScrapShips();

	protected:
		int32 field_44;
		nStoredProcedureArguments::tScrapShipsRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x00588de8
nAsyncShipProcedures::tScrapShips::~tScrapShips()
{
}
