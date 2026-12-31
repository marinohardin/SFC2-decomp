// Unit:      unsorted/fn_005DF6E2.cpp
// Functions: 0x005df6e2 to 0x005df715, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005df6b5
void fn_005df6b5()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c38b58; its name is not known.
// FUNCTION: STARFLEETOP 0x005df6c6
tMatrix g_00c38b58;

// HYPOTHESIS: a global std::string at 0x00c38b48; its name is not known.
// FUNCTION: STARFLEETOP 0x005df721
// FUNCTION: STARFLEETOP 0x005df715
// FUNCTION: STARFLEETOP 0x005df6e2
std::string g_00c38b48 = "MetaViewPortHandlerNameC";
