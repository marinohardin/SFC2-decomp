// Unit:      unsorted/fn_0069F000.cpp
// Functions: 0x0069f460 and 0x0069f470, not written yet
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
// ~tD3DViewSurfMgr (0x0069f350) is in unsorted/tD3DViewMgr.cpp, which expands it.

#include "unsorted/tAsset.h"
#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global matrix; its name is not known.
// FUNCTION: STARFLEETOP 0x0069f390
tMatrix g_00c7c0c8;

// HYPOTHESIS: the linker folded several functions that return 0 into this address; the symbol
// table files it under tAsset, whose vftable holds it in slot 3.
// FUNCTION: STARFLEETOP 0x0069f470
c_00678500 *tAsset::vfunction4()
{
	return 0;
}
