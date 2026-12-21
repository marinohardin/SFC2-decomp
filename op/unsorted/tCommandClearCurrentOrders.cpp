// Unit:      unsorted/tCommandClearCurrentOrders.cpp
// Functions: 0x00524519 to 0x00524538, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipCommand.h"

// FUNCTION: STARFLEETOP 0x00524519
tCommandClearCurrentOrders::tCommandClearCurrentOrders( int param_1 ) : tShipCommand( 0x10, 10 )
{
	field_10 = (char)param_1;
}

// FUNCTION: STARFLEETOP 0x00524538
int tCommandClearCurrentOrders::vfunction1()
{
	return (int)new tCommandClearCurrentOrders( *this );
}
