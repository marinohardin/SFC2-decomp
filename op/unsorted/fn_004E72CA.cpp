// Unit:      unsorted/fn_004E72CA.cpp
// Functions: 0x004e72ca to 0x004e72e7, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor	// MATCH-ONLY: the global matrix registers an empty destructor at exit
#include "Tiger/tvectormath.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: a global matrix at 0x0092f110; its name is not known. Its empty destructor is the lone
// `ret` at 0x004bd431.
// FUNCTION: STARFLEETOP 0x004e729d
// FUNCTION: STARFLEETOP 0x004e72ae
tMatrix g_0092f110;

// HYPOTHESIS: a vector of pointers at 0x0092f100; its name and element type are not known. Its
// destructor is the folded one of every such vector, so the type is fn_005717f7_vector.
// FUNCTION: STARFLEETOP 0x004e72f3
// FUNCTION: STARFLEETOP 0x004e72e7
// FUNCTION: STARFLEETOP 0x004e72ca
fn_005717f7_vector g_0092f100;
