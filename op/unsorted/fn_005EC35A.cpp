#include <string>
extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ec344
void fn_005ec344()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005ec399
// FUNCTION: STARFLEETOP 0x005ec38d
// FUNCTION: STARFLEETOP 0x005ec35a
std::string g_00c392d8 = "MissionRelayNameC";
