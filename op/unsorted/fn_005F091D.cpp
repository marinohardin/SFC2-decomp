#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f0907
void fn_005f0907()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005f095c
// FUNCTION: STARFLEETOP 0x005f0950
// FUNCTION: STARFLEETOP 0x005f091d
std::string g_00c39600 = "CharacterLogOnRelayNameC";
