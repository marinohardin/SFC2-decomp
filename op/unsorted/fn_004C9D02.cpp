// Unit:      unsorted/fn_004C9D02.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tA3WeaponButton.h"

// HYPOTHESIS: only the constructor and the size are declared. 0x004c9d02 allocates 0x220 bytes;
// the base is assumed to be tWeaponButtonBase, and what follows it is not known.
class tFlashWeaponButton : public tWeaponButtonBase
{
public:
	tFlashWeaponButton();

	char pad1fc[0x220 - 0x1fc];
};

// FUNCTION: STARFLEETOP 0x004c9d02
tFlashWeaponButton *fn_004c9d02()
{
	return new tFlashWeaponButton;
}

// MATCH-ONLY: the class's destructor adds no code: the scalar deleting destructor calls
// ~tWeaponButtonBase directly. It is written out empty so that VC6 emits the deleting destructor
// (HYPOTHESIS: the original's was implicit or empty in the class).
// FUNCTION: STARFLEETOP 0x004c9dc5
tA3WeaponButton::~tA3WeaponButton()
{
}
