// Unit:      unsorted/fn_0042D4FD.cpp
// Functions: 0x0042d4fd to 0x0042d507, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tModelMgr.h"

// HYPOTHESIS: the model manager at 0x008f5340; its name is not known. Its atexit registration is
// fn_0042d507 below.
// FUNCTION: STARFLEETOP 0x0042d4fd
tModelMgr g_008f5340;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0042d513 is not defined in a unit yet.
void fn_0042d513();

// FUNCTION: STARFLEETOP 0x0042d507
void fn_0042d507()
{
	atexit(fn_0042d513);
}
