// Unit:      unsorted/nAsyncDatabaseProcedure__tRepairShips.cpp
// Functions: 0x00568dfb to 0x00568f29, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_RepairShips.h"
#include "unsorted/fn_005686b8_owner.h"

// HYPOTHESIS: the repair records, one per system of a ship, applied in order until the points
// are used up.
extern fn_005686b8_owner g_00c38500[35];

namespace nAsyncDatabaseProcedure
{

// FUNCTION: STARFLEETOP 0x00568f29
void tRepairShips::fn_00568f29( tShip* ship, int points )
{
	c_00451045* state = ( (c_00546027*)ship )->fn_005462de();
	for( int i = 0; i < 35 && (unsigned int)points > 0; i++ )
		points = g_00c38500[i].fn_005686b8( (int)state, points );
}

}
