// Unit:      unsorted/tMapWatchdog.cpp
// Functions: 0x005c5679 to 0x005c576a, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tMapRelayS.h"

#include "unsorted/tMapWatchdog.h"










// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x005c5679
tMapWatchdog::tMapWatchdog()
	: tServerWatchdog( "MapServer", typeid( tMapRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005c5743
// FUNCTION: STARFLEETOP 0x005c575f
tMapWatchdog::~tMapWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005c576a
void* tMapWatchdog::fn_005c576a( void )
{
	return new tMapRelayS;
}
