// Unit:      unsorted/tServerStats_005D4A81.cpp
// Functions: 0x005d4a81 to 0x005d4a81, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: see unsorted/tStatTracker.h.
#define SFCOP_STATCOUNTER_ASSIGN_NOTHROW
#include "unsorted/tServerStats.h"

// FUNCTION: STARFLEETOP 0x005d4a81
tStatCounter<long> tServerStats::fn_005d4a81()
{
	return field_4;
}
