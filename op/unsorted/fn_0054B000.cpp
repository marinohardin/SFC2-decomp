// Unit:      unsorted/fn_0054B000.cpp
// Functions: 0x0054b24c to 0x0054b24c, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the library allocator's construct() instantiation for tMetaMapHex.
// FUNCTION: STARFLEETOP 0x0054b24c
void fn_0054b24c(tMetaMapHex* _P, const tMetaMapHex& _V)
{
	new ((void*)_P) tMetaMapHex(_V);
}
