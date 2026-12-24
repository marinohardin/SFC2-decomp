// Unit:      unsorted/fn_004C7DB2.cpp
// Functions: 0x004c7db2 to 0x004c7e19, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPushBtnBase.h"

// HYPOTHESIS: the body is empty; the original also stores a base vftable (0x007a2fc4) and makes one
// more call, so a base destructor inlined there is not declared as such yet.
// FUNCTION: STARFLEETOP 0x004c7e19
// FUNCTION: STARFLEETOP 0x004c7db7
tPushBtnBase::~tPushBtnBase()
{
}
