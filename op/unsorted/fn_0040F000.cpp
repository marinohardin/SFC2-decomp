// Unit:      unsorted/fn_0040F000.cpp
// Functions: 0x0040f102 to 0x0040f10c, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tZipInfoMgr.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040f0ec
void fn_0040f0ec()
{
    atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0040f118
// FUNCTION: STARFLEETOP 0x0040f10c
// FUNCTION: STARFLEETOP 0x0040f102
tZipInfoMgr g_008e0678;
