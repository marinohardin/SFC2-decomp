// Unit:      unsorted/fn_005ADEF0.cpp
// Functions: 0x005adef0 to 0x005adf23, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005adeda
void fn_005adeda()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string at 0x00c38808; its name is not known.
// FUNCTION: STARFLEETOP 0x005adf2f
// FUNCTION: STARFLEETOP 0x005adf23
// FUNCTION: STARFLEETOP 0x005adef0
std::string g_00c38808 = "MetaViewPortHandlerNameC";
