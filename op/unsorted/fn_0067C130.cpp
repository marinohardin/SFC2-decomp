// Unit:      unsorted/fn_0067C130.cpp
// Functions: 0x0067c130 to 0x0067c130, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tAsset.h"

// MATCH-ONLY: the original expands the base destructor into this class's; not claimed.
inline tBoundAsset::~tBoundAsset()
{
}

// HYPOTHESIS: the original's destructor is implicit (it stores no vftable before destroying
// field_60, as this written-out one does); it is written out so that the two can be claimed.
// FUNCTION: STARFLEETOP 0x0067c110
// FUNCTION: STARFLEETOP 0x0067c130
tGenericRectAsset::~tGenericRectAsset()
{
}
