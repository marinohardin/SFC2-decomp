// Unit:      unsorted/fn_004BEE21.cpp
// Functions: 0x004bee21 to 0x004bef4d, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSFCRadio.h"

// HYPOTHESIS: a factory for tSFCRadio; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004bef4d
tSFCRadio *fn_004bef4d()
{
	return new tSFCRadio;
}
