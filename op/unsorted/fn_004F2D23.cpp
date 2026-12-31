// Unit:      unsorted/fn_004F2D23.cpp
// Functions: 0x004f2d23 to 0x004f2d23, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"
#include "unsorted/fn_004f2d23_object.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004f2d00
void fn_004f2d00()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name other units use).
// FUNCTION: STARFLEETOP 0x004f2d11
tMatrix gMatrix_00934130;

// FUNCTION: STARFLEETOP 0x004f2d23
fn_004f2d23_object::fn_004f2d23_object()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_30 = 0;
	field_34 = 0;
	field_10 = 1.0f;
	field_38 = 0;
	field_0e = 1;
	field_2c = 0.0f;
}
