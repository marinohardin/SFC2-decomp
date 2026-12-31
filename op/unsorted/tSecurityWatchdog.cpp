// Unit:      unsorted/tSecurityWatchdog.cpp
// Functions: 0x005d07ec to 0x005d08dd, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/fn_005d0426_owner.h"

// The class is in unsorted/tSecurityRelayS.cpp; the constructor needs only its typeid.
class tSecurityRelayS;

#include "unsorted/tSecurityWatchdog.h"










// The class is in the header above; empty lines keep the line numbers.

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d07e0
void fn_005d07e0()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005d07ec
tSecurityWatchdog::tSecurityWatchdog()
	: tServerWatchdog( "SecurityServer", typeid( tSecurityRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005d08b6
// FUNCTION: STARFLEETOP 0x005d08d2
tSecurityWatchdog::~tSecurityWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005d08dd
fn_005d0426_owner *tSecurityWatchdog::fn_005d08dd()
{
	return new fn_005d0426_owner;
}
