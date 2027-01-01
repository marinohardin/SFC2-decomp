#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f0dbf
void fn_005f0dbf()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005f0e14
// FUNCTION: STARFLEETOP 0x005f0e08
// FUNCTION: STARFLEETOP 0x005f0dd5
std::string g_00c39620 = "CharacterLogOnRelayNameC";
