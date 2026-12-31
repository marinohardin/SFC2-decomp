// Unit:      unsorted/tNewsWatchdog.cpp
// Functions: 0x005a6347 to 0x005a6438, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tNewsRelayS;
#include "unsorted/fn_005a5d88_owner.h"

#include "unsorted/tNewsWatchdog.h"

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a633b _$E22
fn_004bd431_Object g_005a633b_object;





// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x005a6347
tNewsWatchdog::tNewsWatchdog()
	: tServerWatchdog( "NewsServer", typeid( tNewsRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005a6411
// FUNCTION: STARFLEETOP 0x005a642d
tNewsWatchdog::~tNewsWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005a6438
void* tNewsWatchdog::fn_005a6438( void )
{
	return new fn_005a5d88_owner;
}
