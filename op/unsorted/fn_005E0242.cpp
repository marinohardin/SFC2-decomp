// Unit:      unsorted/fn_005E0242.cpp
// Functions: 0x005e0242 to 0x005e0275, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e022c
void fn_005e022c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string at 0x00c38bc0; its name is not known.
// FUNCTION: STARFLEETOP 0x005e0281
// FUNCTION: STARFLEETOP 0x005e0275
// FUNCTION: STARFLEETOP 0x005e0242
std::string g_00c38bc0 = "MetaViewPortHandlerNameC";
