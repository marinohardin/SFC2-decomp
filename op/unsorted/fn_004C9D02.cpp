// Unit:      unsorted/fn_004C9D02.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tA3WeaponButton.h"

// MATCH-ONLY: the class's destructor adds no code: the scalar deleting destructor calls
// ~tWeaponButtonBase directly. It is written out empty so that VC6 emits the deleting destructor
// (HYPOTHESIS: the original's was implicit or empty in the class).
// FUNCTION: STARFLEETOP 0x004c9dc5
tA3WeaponButton::~tA3WeaponButton()
{
}
