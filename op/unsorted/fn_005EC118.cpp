#include <string>
extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ec102
void fn_005ec102()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005ec157
// FUNCTION: STARFLEETOP 0x005ec14b
// FUNCTION: STARFLEETOP 0x005ec118
std::string g_00c392c8 = "MissionRelayNameC";
