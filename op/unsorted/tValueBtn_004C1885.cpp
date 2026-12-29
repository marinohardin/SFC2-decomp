// Unit:      unsorted/tValueBtn_004C1885.cpp
// Functions: 0x004c1885 to 0x004c18a1, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tValueBtn.h"

// MATCH-ONLY: the original expands tButton's destructor here; unsorted/tButton.cpp defines it
// out of line.
inline tButton::~tButton()
{
}

// The deleting destructor is emitted with the vftables the destructor stores.
// FUNCTION: STARFLEETOP 0x004c198f
// FUNCTION: STARFLEETOP 0x004c18a1
tValueBtn::~tValueBtn()
{
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c246d ??_EtValueBtn@@WBBA@AEPAXI@Z
