#include <stdlib.h>
#include "unsorted/tPlayerRelayCCreator.h"
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x005ff9b1
void fn_005ff9b1()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005ff9c2
tMatrix g_00c39dc8;

// FUNCTION: STARFLEETOP 0x005ff9d4
tPlayerRelayC::tPlayerRelayC()
{
}

// FUNCTION: STARFLEETOP 0x005ff9e6
// FUNCTION: STARFLEETOP 0x005ffa02
tPlayerRelayC::~tPlayerRelayC()
{
	field_b8.Enter();
	field_b8.Leave();
}
