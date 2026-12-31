// Unit:      unsorted/fn_00554CE4.cpp
// Functions: 0x00554cd8 to 0x00554d47, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00554cd8
void fn_00554cd8() { atexit( fn_004bd431 ); }
