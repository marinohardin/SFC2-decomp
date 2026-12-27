// Unit:      unsorted/tShipWatchdog.cpp
// Functions: 0x0058fb94 to 0x0058fc85, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tShipRelayS;

#include "unsorted/fn_0058d7fa_owner.h"
// The class is in the header above; empty lines keep the line numbers.







#include "unsorted/tShipWatchdog.h"










// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x0058fb94
tShipWatchdog::tShipWatchdog()
	: tServerWatchdog( "ShipServer", typeid( tShipRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x0058fc5e
// FUNCTION: STARFLEETOP 0x0058fc7a
tShipWatchdog::~tShipWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x0058fc85
void* tShipWatchdog::fn_0058fc85( void )
{
	return new fn_0058d7fa_owner;
}
