// Unit:      unsorted/fn_00670000.cpp
// Functions: 0x00670220 to 0x00670250, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tTypefaceName.h"

// HYPOTHESIS: the typeface table is defined here, since these two functions construct and
// destroy it. 0x00670220 is left unclaimed: the original has the atexit registration expanded
// in it, and the rebuilt initializer calls a separate one.
tTypefaceName gTypefaceTable[56];

// MATCH-ONLY: the table's atexit destructor, which the compiler writes, claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00670250 _$E3
