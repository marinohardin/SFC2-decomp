// Unit:      unsorted/fn_00710000.cpp
// Functions: 0x00710f70 to 0x00710fc0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Log/Log.h"

// The deleting destructor of tCleanupGlobalPointer<nLog::tLog>.
// ~tCleanupGlobalPointer is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x00710f70 ??_G?$tCleanupGlobalPointer@VtLog@nLog@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCleanupGlobalPointer< nLog::tLog >;
