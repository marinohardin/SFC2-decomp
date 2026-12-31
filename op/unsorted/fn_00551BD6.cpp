// Unit:      unsorted/fn_00551BD6.cpp
// Functions: 0x00551bd6 to 0x00551c24, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00551c24
void fn_00551c24() { atexit( fn_004bd431 ); }
