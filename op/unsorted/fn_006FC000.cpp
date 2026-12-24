// Unit:      unsorted/fn_006FC000.cpp
// Functions: 0x006fcc80 to 0x006fcfb0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/DynamicAllocator.h"

// The deleting destructor of tCleanupGlobalPointer<tDynamicAllocator>.
// ~tCleanupGlobalPointer is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x006fcfb0 ??_G?$tCleanupGlobalPointer@VtDynamicAllocator@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCleanupGlobalPointer< tDynamicAllocator >;
