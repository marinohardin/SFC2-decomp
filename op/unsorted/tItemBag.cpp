// Unit:      unsorted/tItemBag.cpp
// Functions: 0x0066d650 to 0x0066d670, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tBag.h"

// HYPOTHESIS: a global item bag, constructed by 0x0066d650 and destroyed by the function below; its
// original name is not known.
tItemBag g_00c672a8;

// MATCH-ONLY: the bag's atexit destructor, which the compiler writes, claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0066d670 _$E3
