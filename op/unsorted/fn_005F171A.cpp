#include <stdlib.h>
#include <string>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f1704
void fn_005f1704()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005f1759
// FUNCTION: STARFLEETOP 0x005f174d
// FUNCTION: STARFLEETOP 0x005f171a
std::string g_00c39640 = "CharacterLogOnRelayNameC";
