#include <string>
extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005eb718
void fn_005eb718()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005eb76d
// FUNCTION: STARFLEETOP 0x005eb761
// FUNCTION: STARFLEETOP 0x005eb72e
std::string g_00c391f8 = "MetaViewPortHandlerNameC";
