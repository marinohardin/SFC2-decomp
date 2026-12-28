// Unit:      unsorted/fn_0040AAAF.cpp
// Functions: 0x0040aaaf to 0x0040aabc, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSFCTexMgr.h"

// HYPOTHESIS: the texture handle table at 0x00894b28 (unsorted/tSfcApp3d.cpp); its name is not
// known.
// FUNCTION: STARFLEETOP 0x0040aaaf
tTexMgr g_00894b28 = 0;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0040aac8 is not defined in a unit yet.
void fn_0040aac8();

// FUNCTION: STARFLEETOP 0x0040aabc
void fn_0040aabc()
{
	atexit(fn_0040aac8);
}
