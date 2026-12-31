#include <string>
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005efcb1
void fn_005efcb1()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005efd06
// FUNCTION: STARFLEETOP 0x005efcfa
// FUNCTION: STARFLEETOP 0x005efcc7
std::string g_00c395e0 = "MissionRelayNameC";

// HYPOTHESIS: a global tMatrix at 0x00c39598; its name is not known.
// FUNCTION: STARFLEETOP 0x005efd18
tMatrix g_00c39598;
