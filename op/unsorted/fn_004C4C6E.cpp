// Unit:      unsorted/fn_004C4C6E.cpp
// Functions: 0x004c4c6e to 0x004c4cc0, 9 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHelpMgr_SFC.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the global help manager; its name is not known.
// FUNCTION: STARFLEETOP 0x004c4cb6
tHelpMgr_SFC g_009252b8;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004c4ccc is not defined in a unit yet.
void fn_004c4ccc();

// FUNCTION: STARFLEETOP 0x004c4cc0
void fn_004c4cc0()
{
	atexit(fn_004c4ccc);
}
