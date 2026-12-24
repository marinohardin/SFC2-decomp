// Unit:      unsorted/fn_004C9D02.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tA3WeaponButton.h"

#include "unsorted/tFlashWeaponButton.h"
// The class is in unsorted/tFlashWeaponButton.h; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x004c9d02
tFlashWeaponButton *fn_004c9d02()
{
	return new tFlashWeaponButton;
}

// FUNCTION: STARFLEETOP 0x004c9d37
tFlashWeaponButton::tFlashWeaponButton()
{
	field_40 |= 8;
}

// MATCH-ONLY: the class's destructor adds no code: the scalar deleting destructor calls
// ~tWeaponButtonBase directly. It is written out empty so that VC6 emits the deleting destructor
// (HYPOTHESIS: the original's was implicit or empty in the class).
// FUNCTION: STARFLEETOP 0x004c9dc5
tA3WeaponButton::~tA3WeaponButton()
{
}
