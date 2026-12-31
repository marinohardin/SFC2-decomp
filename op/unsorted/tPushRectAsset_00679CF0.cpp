// Unit:      unsorted/tPushRectAsset_00679CF0.cpp
// Functions: 0x00679cf0 to 0x00679cf0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define c_00678500_shared_entry 1	// MATCH-ONLY: see the header
#include "unsorted/tButtonAsset_dtor.h"

// FUNCTION: STARFLEETOP 0x00679cd0
// FUNCTION: STARFLEETOP 0x00679cf0
tPushRectAsset::~tPushRectAsset()
{
}

// MATCH-ONLY: never called; the empty destructor stores no vftable, so this references it and
// VC6 emits the deleting destructor 0x00679cd0.
void fn_00679cd0_emit()
{
	new tPushRectAsset;
}
