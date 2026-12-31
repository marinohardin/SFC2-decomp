// Unit:      unsorted/tMapWatchdog.cpp
// Functions: 0x005c5679 to 0x005c576a, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tMapRelayS.h"

#include "unsorted/tMapWatchdog.h"










// The class is in the header above; empty lines keep the line numbers.

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c566d
void fn_005c566d()
{
	atexit( fn_004bd431 );
}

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

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c57b4
void fn_005c57b4()
{
	atexit( fn_004bd431 );
}
