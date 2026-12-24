// Unit:      unsorted/tSpecEntry.cpp
// Functions: 0x0058ff4d to 0x0059037f, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSpecEntry.h"

// HYPOTHESIS: the destructor differs in one call: the original destroys the member at +0x88 with
// tStreamable's destructor, this one with tDamageState's.
// FUNCTION: STARFLEETOP 0x00590028
// FUNCTION: STARFLEETOP 0x00590044
tSpecEntry::~tSpecEntry()
{
}
