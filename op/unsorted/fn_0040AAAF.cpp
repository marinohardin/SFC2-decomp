// Unit:      unsorted/fn_0040AAAF.cpp
// Functions: 0x0040aaaf to 0x0040aabc, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSFCTexMgr.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x0040aa82
void fn_0040aa82()
{
    atexit(fn_004bd431);
}

// HYPOTHESIS: a global tMatrix at 0x00898b38; its name is not known.
// FUNCTION: STARFLEETOP 0x0040aa93
tMatrix g_00898b38;

// HYPOTHESIS: the texture handle table at 0x00894b28 (unsorted/tSfcApp3d.cpp); its name is not
// known.
// FUNCTION: STARFLEETOP 0x0040aaaf
tTexMgr g_00894b28 = 0;

// HYPOTHESIS: the atexit registration of the table above.
void fn_0040aac8();

// FUNCTION: STARFLEETOP 0x0040aabc
void fn_0040aabc()
{
	atexit(fn_0040aac8);
}

// HYPOTHESIS: the cleanup that 0x0040aabc registers: the destructor of the table at 0x00894b28.
// FUNCTION: STARFLEETOP 0x0040aac8
void fn_0040aac8()
{
    g_00894b28.~tTexMgr();
}
