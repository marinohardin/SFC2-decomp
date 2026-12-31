// Unit:      unsorted/tModel0_0042DEF5.cpp
// Functions: 0x0042ded2 to 0x0042def5, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: tMatrix declares no destructor here.
// FUNCTION: STARFLEETOP 0x0042ded2
void fn_0042ded2()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008f5840; its name is not known.
// FUNCTION: STARFLEETOP 0x0042dee3
tMatrix g_008f5840;
