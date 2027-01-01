// Unit:      unsorted/fn_0042D4FD.cpp
// Functions: 0x0042d4fd to 0x0042d507, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tModelMgr.h"

#include "Tiger/tvectormath.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x0042d4d0
void fn_0042d4d0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix, built with the default mode; its name is not known.
// FUNCTION: STARFLEETOP 0x0042d4e1
tMatrix g_008f5768;

// HYPOTHESIS: the model manager at 0x008f5340; its name is not known.
// FUNCTION: STARFLEETOP 0x0042d513
// FUNCTION: STARFLEETOP 0x0042d507
// FUNCTION: STARFLEETOP 0x0042d4fd
tModelMgr g_008f5340;
