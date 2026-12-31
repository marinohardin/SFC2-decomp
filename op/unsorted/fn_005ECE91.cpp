#include <stdlib.h>
#include <string>
#include "Tiger/tvectormath.h"
#include "unsorted/g_00c39410_Owner.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ece64
void fn_005ece64()
{
    atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005ece75
tMatrix g_00c39430;

// FUNCTION: STARFLEETOP 0x005eced0
// FUNCTION: STARFLEETOP 0x005ecec4
// FUNCTION: STARFLEETOP 0x005ece91
std::string g_00c39420 = "MissionRelayNameC";
// FUNCTION: STARFLEETOP 0x005ecf26
// FUNCTION: STARFLEETOP 0x005ecf1a
// FUNCTION: STARFLEETOP 0x005ecee7
std::string g_00c39410_Owner::g_00c39410 = "Missions";
