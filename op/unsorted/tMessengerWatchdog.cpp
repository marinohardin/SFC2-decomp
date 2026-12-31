// Unit:      unsorted/tMessengerWatchdog.cpp
// Functions: 0x005cf232 to 0x005cf323, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tMessengerRelayS.h"

#include "unsorted/tMessengerWatchdog.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cf226
void fn_005cf226()
{
	atexit( fn_004bd431 );
}
// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x005cf232
tMessengerWatchdog::tMessengerWatchdog()
	: tServerWatchdog( "MessengerServer", typeid( tMessengerRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005cf2fc
// FUNCTION: STARFLEETOP 0x005cf318
tMessengerWatchdog::~tMessengerWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005cf323
tMessengerRelayS *tMessengerWatchdog::fn_005cf323()
{
	return new tMessengerRelayS;
}
