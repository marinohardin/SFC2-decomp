// Unit:      unsorted/fn_004D6000.cpp
// Functions: 0x004d6033 to 0x004d6078, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tA3WeaponButton.h"

// MATCH-ONLY: a helper with no original address, never called. The call is not expanded, which
// makes VC6 emit tWeaponButtonBase's inline destructor (0x004d6078) in this unit.
#pragma inline_depth(0)
void mEmitWeaponButtonBaseDtor( tWeaponButtonBase *button )
{
	button->tWeaponButtonBase::~tWeaponButtonBase();
}
#pragma inline_depth()
