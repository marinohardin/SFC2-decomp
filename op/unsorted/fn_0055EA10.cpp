// Unit:      unsorted/fn_0055EA10.cpp
// Functions: 0x0055ea04 to 0x0055ea10, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055ea04
void fn_0055ea04() { atexit( fn_004bd431 ); }
