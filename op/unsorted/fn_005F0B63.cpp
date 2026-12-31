#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f0b4d
void fn_005f0b4d()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005f0ba2
// FUNCTION: STARFLEETOP 0x005f0b96
// FUNCTION: STARFLEETOP 0x005f0b63
std::string g_00c39610 = "CharacterLogOnRelayNameC";
