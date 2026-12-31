// Unit:      unsorted/tTextButtonAsset_0067A030.cpp
// Functions: 0x0067a030 to 0x0067a030, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define c_00678500_shared_entry 1	// MATCH-ONLY: see the header
#include "unsorted/tButtonAsset_dtor.h"

// FUNCTION: STARFLEETOP 0x0067a010
// FUNCTION: STARFLEETOP 0x0067a030
tTextButtonAsset::~tTextButtonAsset()
{
}

// MATCH-ONLY: never called; the empty destructor stores no vftable, so this references it and
// VC6 emits the deleting destructor 0x0067a010.
void fn_0067a010_emit()
{
	new tTextButtonAsset;
}
