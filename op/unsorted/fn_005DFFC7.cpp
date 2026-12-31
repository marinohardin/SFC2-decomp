// Unit:      unsorted/fn_005DFFC7.cpp
// Functions: 0x005dffc7 to 0x005dfffa, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005dffb1
void fn_005dffb1()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string at 0x00c38bb0; its name is not known.
// FUNCTION: STARFLEETOP 0x005e0006
// FUNCTION: STARFLEETOP 0x005dfffa
// FUNCTION: STARFLEETOP 0x005dffc7
std::string g_00c38bb0 = "MetaViewPortHandlerNameC";
