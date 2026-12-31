// Unit:      unsorted/fn_00504BFA.cpp
// Functions: 0x00504bd7 to 0x00504bff, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00504bd7
void fn_00504bd7()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name tFx_Pulsar uses).
// FUNCTION: STARFLEETOP 0x00504be8
tMatrix gMatrix_00967550;
