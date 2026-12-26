// Unit:      unsorted/tPart.cpp
// Functions: 0x00434d89 to 0x00434d89, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: declares the member below in the widely included header.
#define TPART_FN_00434D89
#include "Tiger/tpart.h"

// HYPOTHESIS: a second copy of tPart::mIsCommon's body (claimed at 0x00673940), so it is
// given the symbol table's name.
// FUNCTION: STARFLEETOP 0x00434d89
iTruth tPart::fn_00434d89( tPart* otherPart )
{
	return otherPart == this;
}
