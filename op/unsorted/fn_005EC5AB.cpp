#include <string>
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ec595
void fn_005ec595()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005ec5ea
// FUNCTION: STARFLEETOP 0x005ec5de
// FUNCTION: STARFLEETOP 0x005ec5ab
std::string g_00c39330 = "MissionRelayNameC";

// HYPOTHESIS: a global matrix, named by its address; its default constructor is the initializer.
// FUNCTION: STARFLEETOP 0x005ec5fc
tMatrix g_00c392e8;
