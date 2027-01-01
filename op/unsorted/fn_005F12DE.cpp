#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f12c8
void fn_005f12c8()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005f131d
// FUNCTION: STARFLEETOP 0x005f1311
// FUNCTION: STARFLEETOP 0x005f12de
std::string g_00c39630 = "CharacterLogOnRelayNameC";
