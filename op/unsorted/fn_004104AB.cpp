// Unit:      unsorted/fn_004104AB.cpp
// Functions: 0x004104ab to 0x004105b4, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0090be9c_type.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00410488
void fn_00410488()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix (identity, 3x4); its name is not known.
// FUNCTION: STARFLEETOP 0x00410499
tMatrix g_008e0838;

// FUNCTION: STARFLEETOP 0x004105b4
float fn_0090be9c_type::fn_004105b4()
{
    return (double)vfunction7() / (double)field_20;
}
