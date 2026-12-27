// Unit:      unsorted/tEconomyWatchdog.cpp
// Functions: 0x005a8cfa to 0x005a8deb, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"

#include "unsorted/tEconomyWatchdog.h"










// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x005a8cfa
tEconomyWatchdog::tEconomyWatchdog()
	: tServerWatchdog( "EconomyServer", typeid( tEconomyRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005a8dc4
// FUNCTION: STARFLEETOP 0x005a8de0
tEconomyWatchdog::~tEconomyWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005a8deb
void* tEconomyWatchdog::fn_005a8deb( void )
{
	return new tEconomyRelayS;
}
