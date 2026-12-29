// Unit:      unsorted/tGenericRectAsset_0067C130.cpp
// Functions: 0x0067c130 to 0x0067c130, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tAsset.h"

// MATCH-ONLY: the original expands the base destructor into this class's; not claimed.
inline tBoundAsset::~tBoundAsset()
{
}

// MATCH-ONLY: never called; it makes the compiler emit tGenericRectAsset's vftable and with it
// the deleting destructor and the implicit destructor claimed below.
void fn_0067c130_emit()
{
	tGenericRectAsset rect;
}

// FUNCTION: STARFLEETOP 0x0067c110 ??_GtGenericRectAsset@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0067c130 ??1tGenericRectAsset@@UAE@XZ
